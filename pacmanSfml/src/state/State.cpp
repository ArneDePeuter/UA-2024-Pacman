#include "State.h"

void State::clickButtons(float x, float y) {
    for (const auto &button: buttons) {
        if (button->isPressed(x,y)) {
            button->press();
            return;
        }
    }
}

void State::render(sf::RenderWindow &window) {
    renderButtons(window);
}

void State::renderButtons(sf::RenderWindow &window) {
    for (const auto &button: buttons) {
        button->draw(window);
    }
}