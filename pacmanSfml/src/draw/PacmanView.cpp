#include "PacmanView.h"
#include "Camera.h"

PacmanView::PacmanView(const std::shared_ptr<Camera> &camera, const sf::Texture &texture, const std::shared_ptr<Pacman> &pacman)
: View(camera), sprite(), pacman(pacman), moved(false) {
    camera->setTexture(sprite, texture);
    Pos pos = pacman->getPos();
    std::pair<float,float> vPos = camera->getViewPos(pos.getX(), pos.getY());
    sprite.setPosition(vPos.first, vPos.second);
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
        Pos pos = pacman->getPos();
        std::pair<float,float> vPos = camera->getViewPos(pos.getX(), pos.getY());
        sprite.setPosition(vPos.first, vPos.second);
    }
    window.draw(sprite);
}
