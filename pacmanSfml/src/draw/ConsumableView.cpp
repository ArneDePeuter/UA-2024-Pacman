#include "ConsumableView.h"


ConsumableView::ConsumableView(const std::shared_ptr<Camera> &camera, float worldX, float worldY, std::shared_ptr<sf::Texture> texture)
: ModelView(camera, worldX, worldY) {
    this->camera->setTexture(sprite, *texture);
    this->camera->setPosition(sprite, worldX, worldY);
}

bool ConsumableView::onConsumed() {
    consumed = true;
    return true;
}

void ConsumableView::draw(sf::RenderTarget &target) {
    if (consumed) return;
    target.draw(sprite);
}

bool ConsumableView::isConsumed() const {
    return consumed;
}

