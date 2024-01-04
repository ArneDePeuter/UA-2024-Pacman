#include "GhostView.h"
#include "Camera.h"
#include <utility>

GhostView::GhostView(std::shared_ptr<Camera> camera, Animator animator, std::shared_ptr<Ghost> ghost)
        : View(std::move(camera)), animator(std::move(animator)), sprite(), ghost(std::move(ghost)), updatePosition(true), updateAnimation(true) {}

void GhostView::update(float deltaTimeSeconds) {
    animator.update(deltaTimeSeconds);
}

void GhostView::handleEvent(SubjectEvent event) {
    switch (event) {
        case SubjectEvent::moved:
            updatePosition = true;
        case SubjectEvent::changedDirection:
        case SubjectEvent::changedState:
            updateAnimation = true;
        default:
            return;
    }
}

void GhostView::draw(sf::RenderTarget &target) {
    if (updatePosition) {
        Pos pos = ghost->getPos();
        std::pair<float,float> vPos = camera->getViewPos(pos.getX(), pos.getY());
        sprite.setPosition(vPos.first, vPos.second);
        updatePosition = false;
    }
    if (updateAnimation) {
        animator.setAnimation(hash(ghost->getState(), ghost->getDirection()));
        updateAnimation = false;
    }
    if (animator.isExpiredTexture()) {
        camera->setTexture(sprite, animator.getFrame());
    }
    target.draw(sprite);
}

int GhostView::hash(GhostState state, Direction dir) {
    switch (state) {
        case GhostState::frozen:
        case GhostState::feared:
            return (int)state;
        case GhostState::scatter:
            return hash(GhostState::chase, dir);
        default:
            //shift by 3 because there are 5 directions and you need 3 bits for that
            return (int)state<<3 | (int)dir;
    }
}
