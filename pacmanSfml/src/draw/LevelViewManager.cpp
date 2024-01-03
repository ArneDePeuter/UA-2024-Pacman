#include "LevelViewManager.h"
#include "../singleton/SFMLContainer.h"
#include <utility>

LevelViewManager::LevelViewManager(int screenWidth, int screenHeight, int mapWidth, int mapHeight): backGroundNeedUpdate(true) {
    camera = std::make_shared<Camera>(screenWidth, screenHeight, mapWidth, mapHeight);
}

void LevelViewManager::draw(sf::RenderTarget &target) {
    if (backGroundNeedUpdate) {
        updateBackground();
        backGroundNeedUpdate = false;
    }
    target.draw(background);

    for (const auto &ghostView: ghostViews) {
        ghostView->draw(target);
    }
    pacmanView->draw(target);
}

void LevelViewManager::createPacmanView(std::shared_ptr<Pacman> pacman) {
    pacmanView = std::make_shared<PacmanView>(camera, SFMLContainer::getInstance().getPacmanTexture(), pacman);
    pacman->addObserver(pacmanView);
}

void LevelViewManager::createBlinkyView(std::shared_ptr<Blinky> blinky) {
    std::shared_ptr<GhostView> ghostView = std::make_shared<GhostView>(camera, SFMLContainer::getInstance().getBlinkyTexture(), blinky);
    blinky->addObserver(ghostView);
    ghostViews.push_front(ghostView);
}

void LevelViewManager::createPathNodeView(std::shared_ptr<PathNode> pathNode) {
    backGroundNeedUpdate = true;
    std::shared_ptr<PathNodeView> pathNodeView = std::make_shared<PathNodeView>(camera, pathNode);
    pathNode->addObserver(pathNodeView);
    pathNodeViews.push_front(pathNodeView);
}

void LevelViewManager::createPowerDotView(std::shared_ptr<PowerDot> powerDot) {}

void LevelViewManager::createDotView(std::shared_ptr<Dot> dot) {}

void LevelViewManager::setLevel(std::shared_ptr<Level> newLevel) {
    level = std::move(newLevel);
}

void LevelViewManager::updateBackground() {
    sf::RenderTexture backgroundTarget;
    backgroundTarget.clear(sf::Color::Blue);
    backgroundTarget.create(camera->getScreenWidth(), camera->getScreenHeight());

    for (const auto &pathNodeView: pathNodeViews) {
        pathNodeView->draw(backgroundTarget);
    }

    backgroundTexture = backgroundTarget.getTexture();
    background.setTexture(backgroundTexture);
    background.setScale(1, -1);
    background.setPosition(0,(float)camera->getScreenHeight());
}