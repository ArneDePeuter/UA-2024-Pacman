#include "LevelViewManager.h"
#include "../singleton/SFMLContainer.h"
#include <utility>

LevelViewManager::LevelViewManager(std::shared_ptr<Camera> camera): camera(std::move(camera)) {}

void LevelViewManager::draw(sf::RenderTarget &target) {
    for (const auto &pathNode: pathNodeViews) {
        pathNode->draw(target);
    }

    for (const auto &consumableView: consumableViews) {
        if (consumableView->isConsumed()) {
            consumableViews.remove(consumableView);
            return;
        }
        consumableView->draw(target);
    }

    for (const auto &ghostView: ghostViews) {
        ghostView->draw(target);
    }

    pacmanView->draw(target);
}

void LevelViewManager::updateAnimations(float deltaTimeSeconds) {
    pacmanView->updateAnimation(deltaTimeSeconds);
    for (const auto &ghostView: ghostViews) {
        ghostView->updateAnimation(deltaTimeSeconds);
    }
}

void LevelViewManager::createPacmanView(Pacman &pacman) {
    float worldX = pacman.getPos().getX();
    float worldY = pacman.getPos().getY();
    Direction dir = pacman.getDirection();
    Animator animator = Animator(SFMLContainer::getInstance().getPacmanAnimations());
    pacmanView = std::make_shared<PacmanView>(camera, worldX, worldY, dir, animator);
    pacman.subscribeMoveEvent(pacmanView);
    pacman.subscribeChangedDirectionEvent(pacmanView);
}

void LevelViewManager::createBlinkyView(Blinky &blinky) {
    float worldX = blinky.getPos().getX();
    float worldY = blinky.getPos().getY();
    Direction dir = blinky.getDirection();
    GhostState state = blinky.getState();
    Animator animator = Animator(SFMLContainer::getInstance().getBlinkyAnimations());
    std::shared_ptr<GhostView> ghostView = std::make_shared<GhostView>(camera, worldX, worldY, dir, state, animator);
    blinky.subscribeMoveEvent(ghostView);
    blinky.subscribeChangedDirectionEvent(ghostView);
    blinky.subscribeChangedGhostStateEvent(ghostView);
    ghostViews.push_front(ghostView);
}

void LevelViewManager::createPathNodeView(PathNode &pathNode) {
    float worldX = pathNode.getPos().getX();
    float worldY = pathNode.getPos().getY();
    std::map<Direction, std::pair<float,float>> neighbours;
    for (Direction d: allDirections()) {
        std::shared_ptr<PathNode> neighbour = pathNode.getNeighbour(d);
        if (neighbour == nullptr) {
            neighbours[d] = std::make_pair(0.f, 0.f);
        } else {
            neighbours[d] = std::make_pair(neighbour->getPos().getX(), neighbour->getPos().getY());
        }
    }
    std::shared_ptr<PathNodeView> pathNodeView = std::make_shared<PathNodeView>(camera, worldX, worldY, neighbours, pathNode.isWalkableByPacman());
    pathNodeViews.push_front(pathNodeView);
}

void LevelViewManager::createPowerDotView(PowerDot &powerDot) {
    float worldX = powerDot.getPos().getX();
    float worldY = powerDot.getPos().getY();
    std::shared_ptr<sf::Texture> texture = SFMLContainer::getInstance().getPowerDotTexture();
    std::shared_ptr<ConsumableView> consumableView = std::make_shared<ConsumableView>(camera, worldX, worldY, texture);
    powerDot.subscribeConsumedEvent(consumableView);
    consumableViews.push_front(consumableView);
}

void LevelViewManager::createDotView(Dot &dot) {
    float worldX = dot.getPos().getX();
    float worldY = dot.getPos().getY();
    std::shared_ptr<sf::Texture> texture = SFMLContainer::getInstance().getDotTexture();
    std::shared_ptr<ConsumableView> consumableView = std::make_shared<ConsumableView>(camera, worldX, worldY, texture);
    dot.subscribeConsumedEvent(consumableView);
    consumableViews.push_front(consumableView);
}
