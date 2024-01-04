#include "LevelViewManager.h"
#include "../singleton/SFMLContainer.h"

LevelViewManager::LevelViewManager(int screenWidth, int screenHeight, int mapWidth, int mapHeight): backGroundNeedUpdate(true) {
    camera = std::make_shared<Camera>(screenWidth, screenHeight, mapWidth, mapHeight);
}

void LevelViewManager::draw(sf::RenderTarget &target) {
    if (backGroundNeedUpdate) {
        updateBackground();
        backGroundNeedUpdate = false;
    }
    target.draw(background);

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

void LevelViewManager::update(float deltaTimeSeconds) {
    pacmanView->update(deltaTimeSeconds);
    for (const auto &ghostView: ghostViews) {
        ghostView->update(deltaTimeSeconds);
    }
}

void LevelViewManager::updateBackground() {
    sf::RenderTexture backgroundTarget;
    backgroundTarget.create(camera->getScreenWidth(), camera->getScreenHeight());
    backgroundTarget.clear(sf::Color::Black);

    for (const auto &pathNodeView: pathNodeViews) {
        pathNodeView->draw(backgroundTarget);
    }

    backgroundTexture = backgroundTarget.getTexture();
    background.setTexture(backgroundTexture);
    background.setScale(1, -1);
    background.setPosition(0,(float)camera->getScreenHeight());
}

void LevelViewManager::createPacmanView(std::shared_ptr<Pacman> pacman) {
    pacmanView = std::make_shared<PacmanView>(camera, Animator(SFMLContainer::getInstance().getPacmanAnimations()), pacman);
    pacman->addObserver(pacmanView);
}

void LevelViewManager::createBlinkyView(std::shared_ptr<Blinky> blinky) {
    std::shared_ptr<GhostView> ghostView = std::make_shared<GhostView>(camera, Animator(SFMLContainer::getInstance().getBlinkyAnimations()), blinky);
    blinky->addObserver(ghostView);
    ghostViews.push_front(ghostView);
}

void LevelViewManager::createPathNodeView(std::shared_ptr<PathNode> pathNode) {
    backGroundNeedUpdate = true;
    std::shared_ptr<PathNodeView> pathNodeView = std::make_shared<PathNodeView>(camera, pathNode);
    pathNode->addObserver(pathNodeView);
    pathNodeViews.push_front(pathNodeView);
}

void LevelViewManager::createPowerDotView(std::shared_ptr<PowerDot> powerDot) {
    std::shared_ptr<ConsumableView> consumableView = std::make_shared<ConsumableView>(camera, SFMLContainer::getInstance().getPowerDotTexture(), powerDot);
    powerDot->addObserver(consumableView);
    consumableViews.push_front(consumableView);
}

void LevelViewManager::createDotView(std::shared_ptr<Dot> dot) {
    std::shared_ptr<ConsumableView> consumableView = std::make_shared<ConsumableView>(camera, SFMLContainer::getInstance().getDotTexture(), dot);
    dot->addObserver(consumableView);
    consumableViews.push_front(consumableView);
}
