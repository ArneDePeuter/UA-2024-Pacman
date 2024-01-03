#include "PacmanView.h"
#include "Camera.h"
#include <utility>

PacmanView::PacmanView(std::shared_ptr<Camera> camera, const sf::Texture &texture, std::shared_ptr<Pacman> pacman)
: View(std::move(camera)), sprite(), pacman(std::move(pacman)), moved(false) {
    this->camera->setTexture(sprite, texture);
    Pos pos = this->pacman->getPos();
    std::pair<float,float> vPos = this->camera->getViewPos(pos.getX(), pos.getY());
    sprite.setPosition(vPos.first, vPos.second);
}

void PacmanView::handleEvent(SubjectEvent event) {
    switch (event) {
        case SubjectEvent::moved:
            moved = true;
        case SubjectEvent::changedDirection:
        default:
            return;
    }
}

void PacmanView::draw(sf::RenderWindow &window) {
    if (moved) {
        Pos pos = pacman->getPos();
        std::pair<float,float> vPos = camera->getViewPos(pos.getX(), pos.getY());
        sprite.setPosition(vPos.first, vPos.second);
        moved = false;
    }
    window.draw(sprite);
}
