#include "LevelViewManager.h"
#include "../singleton/SFMLContainer.h"

LevelViewManager::LevelViewManager(int screenWidth, int screenHeight, int mapWidth, int mapHeight) {
    camera = std::make_shared<Camera>(screenWidth, screenHeight, mapWidth, mapHeight);
}

void LevelViewManager::draw(sf::RenderWindow &window) {
    for (const auto &pathNodeView: pathNodeViews) {
        pathNodeView->draw(window);
    }
    pacmanView->draw(window);
}

void LevelViewManager::createPacmanView(const std::shared_ptr<Pacman> &pacman) {
    pacmanView = std::make_shared<PacmanView>(camera, SFMLContainer::getInstance().getPacmanTexture(), pacman);
    pacman->addObserver(pacmanView);
}

void LevelViewManager::createBlinkyView(const std::shared_ptr<Blinky> &blinky) {}

void LevelViewManager::createPathNodeView(const std::shared_ptr<PathNode> &pathNode) {
    std::shared_ptr<PathNodeView> pathNodeView = std::make_shared<PathNodeView>(camera, pathNode);
    pathNode->addObserver(pathNodeView);
    pathNodeViews.push_front(pathNodeView);
}

void LevelViewManager::createPowerDotView(const std::shared_ptr<PowerDot> &powerDot) {}

void LevelViewManager::createDotView(const std::shared_ptr<Dot> &dot) {}

void LevelViewManager::setLevel(const std::shared_ptr<Level> &newLevel) {
    level = newLevel;
}