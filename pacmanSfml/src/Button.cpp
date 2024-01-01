#include "Button.h"

Button::Button(const sf::RectangleShape &rect, const sf::Text &text, const std::function<void()> &pressFunction)
: rect(rect), text(text), pressFunction(pressFunction) {}

bool Button::isPressed(float x, float y) const {
    sf::Vector2f rectPosition = rect.getPosition();
    sf::Vector2f rectSize = rect.getSize();

    return (x >= rectPosition.x && x <= rectPosition.x + rectSize.x &&
            y >= rectPosition.y && y <= rectPosition.y + rectSize.y);
}

void Button::press() const {
    pressFunction();
}

void Button::draw(sf::RenderWindow &window) const {
    window.draw(rect);
    window.draw(text);
}