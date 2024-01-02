#include "ConsumableView.h"

ConsumableView::ConsumableView(const sf::Texture &texture, const std::shared_ptr<Consumable> &consumable)
: texture(texture), consumed(false) {
    setTexture(this->texture);
    Pos pos = consumable->getPos();
    move(pos.getX(), pos.getY());
}

void ConsumableView::handleEvent(SubjectEvent event) {
    switch (event) {
        case SubjectEvent::consumed:
            consumed = true;
        default:
            return;
    }
}

void ConsumableView::draw(sf::RenderWindow &window) {
    if (consumed) return;
    window.draw(sprite);
}