#include "PacmanView.h"
#include "Camera.h"
#include <utility>
#include <iostream>

PacmanView::PacmanView(std::shared_ptr<Camera> camera, Animator animator, std::shared_ptr<Pacman> pacman)
: View(std::move(camera)), animator(std::move(animator)), sprite(), pacman(std::move(pacman)), updatePosition(true), updateAnimation(true) {}

void PacmanView::update(float deltaTimeSeconds) {
    animator.update(deltaTimeSeconds);
}

void PacmanView::handleEvent(SubjectEvent event) {
    switch (event) {
        case SubjectEvent::moved:
            updatePosition = true;
        case SubjectEvent::changedDirection:
            updateAnimation = true;
        default:
            return;
    }
}

void PacmanView::draw(sf::RenderTarget &target) {
    if (updatePosition) {
        Pos pos = pacman->getPos();
        std::pair<float,float> vPos = camera->getViewPos(pos.getX(), pos.getY());
        sprite.setPosition(vPos.first, vPos.second);
        updatePosition = false;
    }
    if (updateAnimation) {
        animator.setAnimation((int)pacman->getDirection());
        updateAnimation = false;
    }
    if (animator.isExpiredTexture()) {
        camera->setTexture(sprite, animator.getFrame());
    }
    target.draw(sprite);
}
