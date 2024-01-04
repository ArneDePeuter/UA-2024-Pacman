#include "ConsumableView.h"
#include <utility>

ConsumableView::ConsumableView(std::shared_ptr<Camera> camera, std::shared_ptr<sf::Texture> texture, const std::shared_ptr<Consumable> &consumable)
: View(std::move(camera)), consumed(false) {
    this->camera->setTexture(sprite, *texture);
    Pos pos = consumable->getPos();
    std::pair<float,float> vPos = this->camera->getViewPos(pos.getX(), pos.getY());
    sprite.setPosition(vPos.first, vPos.second);
}

void ConsumableView::handleEvent(SubjectEvent event) {
    if (event == SubjectEvent::consumed) {
        consumed = true;
    }
}

void ConsumableView::draw(sf::RenderTarget &target) {
    if (consumed) return;
    target.draw(sprite);
}

bool ConsumableView::isConsumed() const {
    return consumed;
}
