#include "State.h"

State::State(StateManager *stateManager, const std::forward_list<Button> &buttons)
: stateManager(stateManager), buttons(buttons) {}

void State::clickButtons(float x, float y) {
    for (const auto &button: buttons) {
        if (button.isPressed(x,y)) {
            button.press();
            return;
        }
    }
}

void State::render(sf::RenderWindow &window) {
    window.clear();
    renderButtons(window);
    window.display();
}

void State::update() {}

void State::renderButtons(sf::RenderWindow &window) {
    for (const auto &button: buttons) {
        button.draw(window);
    }
}

void State::handleEvent(const sf::Event &event) {
    if (event.type == sf::Event::EventType::MouseButtonPressed) {
        clickButtons((float)event.mouseButton.x, (float)event.mouseButton.y);
    }
}


