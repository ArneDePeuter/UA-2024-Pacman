#include "PacmanView.h"
#include "../singleton/SFMLContainer.h"
#include <utility>

PacmanView::PacmanView(std::shared_ptr<Camera> camera, float worldX, float worldY, Direction direction, Animator animator)
: EntityView(std::move(camera), worldX, worldY, direction), animator(std::move(animator)) {}

void PacmanView::updateAnimation(float deltaTimeSeconds) {
    animator.setAnimation(animHash(direction_));
    animator.update(deltaTimeSeconds);
}

void PacmanView::draw(sf::RenderTarget &target) {
    camera->setTexture(sprite, animator.getFrame());
    camera->setPosition(sprite, worldX, worldY);
    target.draw(sprite);
}

int PacmanView::animHash(Direction direction) {
    return (int)direction;
}