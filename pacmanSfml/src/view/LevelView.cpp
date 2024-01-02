#include "LevelView.h"
#include "../singleton/SFMLContainer.h"

void LevelView::draw(sf::RenderWindow &window) {
    pacmanView->draw(window);
}

void LevelView::createPacmanView(const std::shared_ptr<Pacman> &pacman) {
    pacmanView = std::make_shared<PacmanView>(SFMLContainer::getInstance().getPacmanTexture(), pacman);
    pacman->addObserver(pacmanView);
}

void LevelView::createBlinkyView(const std::shared_ptr<Blinky> &blinky) {}

void LevelView::createPathNodeView(const std::shared_ptr<PathNode> &pathNode) {}

void LevelView::createPowerDotView(const std::shared_ptr<PowerDot> &powerDot) {}

void LevelView::createDotView(const std::shared_ptr<Dot> &dot) {}

void LevelView::setLevel(const std::shared_ptr<Level> &newLevel) {
    level = newLevel;
}