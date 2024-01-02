#include "PacmanView.h"

PacmanView::PacmanView(const sf::Texture &texture, const std::shared_ptr<Pacman> &pacman)
: SpriteView(), texture(texture), pacman(pacman), moved(false) {
    setTexture(texture);
    Pos pacmanPos = pacman->getPos();
    move(pacmanPos.getX(), pacmanPos.getY());
}

void PacmanView::handleEvent(SubjectEvent event) {
    switch (event) {
        case SubjectEvent::moved:
            moved = true;
        default:
            return;
    }
}

void PacmanView::draw(sf::RenderWindow &window) {
    if (moved) {
        Pos pacmanPos = pacman->getPos();
        move(pacmanPos.getX(), pacmanPos.getY());
    }
    window.draw(sprite);
}