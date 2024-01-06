#include "GhostView.h"
#include <utility>

GhostView::GhostView(std::shared_ptr<Camera> camera, float worldX, float worldY, Direction direction, GhostState ghostState, Animator animator)
: EntityView(std::move(camera), worldX, worldY, direction), ghostState(ghostState), animator(std::move(animator)) {}

bool GhostView::onChangedGhostState(GhostState state) {
    ghostState = state;
    return true;
}

void GhostView::updateAnimation(float deltaTimeSeconds) {
    animator.setAnimation(animHash(direction_, ghostState));
    animator.update(deltaTimeSeconds);
}

void GhostView::draw(sf::RenderTarget &target) {
    camera->setTexture(sprite, animator.getFrame());
    camera->setPosition(sprite, worldX, worldY);
    target.draw(sprite);
}

int GhostView::animHash(Direction direction, GhostState state) {
    switch (state) {
        case GhostState::frozen:
        case GhostState::feared:
            return (int)state;
        case GhostState::scatter:
            return animHash(direction, GhostState::chase);
        default:
            //shift by 3 because there are 5 directions and you need 3 bits for that
            return (int)state<<3 | (int)direction;
    }
}
