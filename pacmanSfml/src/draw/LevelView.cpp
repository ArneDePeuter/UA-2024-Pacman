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

void LevelView::createPowerDotView(const std::shared_ptr<PowerDot> &powerDot) {
    std::shared_ptr<ConsumableView> consumableView = std::make_shared<ConsumableView>(SFMLContainer::getInstance().getPowerDotTexture(), powerDot);
    consumableViews.push_front(consumableView);
    powerDot->addObserver(consumableView);
}

void LevelView::createDotView(const std::shared_ptr<Dot> &dot) {
    std::shared_ptr<ConsumableView> consumableView = std::make_shared<ConsumableView>(SFMLContainer::getInstance().getDotTexture(), dot);
    consumableViews.push_front(consumableView);
    dot->addObserver(consumableView);
}

void LevelView::setLevel(const std::shared_ptr<Level> &newLevel) {
    level = newLevel;
}