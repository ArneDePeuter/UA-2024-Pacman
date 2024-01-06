#include "ConsumableView.h"
#include <utility>

ConsumableView::ConsumableView(const std::shared_ptr<Camera> &camera, float worldX, float worldY, const sf::Texture &texture)
: ModelView(camera, worldX, worldY), texture(texture) {
    this->camera->setTexture(sprite, texture);
    this->camera->setPosition(sprite, worldX, worldY);
}

bool ConsumableView::onConsumed() {
    consumed = true;
}

void ConsumableView::draw(sf::RenderTarget &target) {
    if (consumed) return;
    target.draw(sprite);
}

bool ConsumableView::isConsumed() const {
    return consumed;
}

