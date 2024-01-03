#include "GhostView.h"

GhostView::GhostView(std::shared_ptr<Camera> camera, const sf::Texture &texture, std::shared_ptr<Ghost> ghost)
: View(std::move(camera)), sprite(), ghost(std::move(ghost)), moved(false) {
    this->camera->setTexture(sprite, texture);
    Pos pos = this->ghost->getPos();
    std::pair<float,float> vPos = this->camera->getViewPos(pos.getX(), pos.getY());
    sprite.setPosition(vPos.first, vPos.second);
}

void GhostView::handleEvent(SubjectEvent event) {
    switch (event) {
        case SubjectEvent::moved:
            moved = true;
        case SubjectEvent::changedDirection:
        case SubjectEvent::changedState:
        default:
            return;
    }
}

void GhostView::draw(sf::RenderWindow &window) {
    if (moved) {
        Pos pos = ghost->getPos();
        std::pair<float,float> vPos = camera->getViewPos(pos.getX(), pos.getY());
        sprite.setPosition(vPos.first, vPos.second);
        moved = false;
    }
    window.draw(sprite);
}