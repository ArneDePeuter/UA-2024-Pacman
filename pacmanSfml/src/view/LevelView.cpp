#include "LevelView.h"

void LevelView::setPacmanView(const std::shared_ptr<PacmanView> &newPacmanView) {
    pacmanView = newPacmanView;
}

void LevelView::draw(sf::RenderWindow &window) {
    pacmanView->draw(window);
}