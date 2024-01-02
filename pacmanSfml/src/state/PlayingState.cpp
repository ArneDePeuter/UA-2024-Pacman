#include "PlayingState.h"

PlayingState::PlayingState(StateManager *stateManager, const std::forward_list<Button> &buttons, const Level &level, const std::shared_ptr<LevelView> &levelView)
: State(stateManager, buttons), level(level), levelView(levelView) {
    stopwatch.prepare();
}

void PlayingState::render(sf::RenderWindow &window) {
    window.clear();
    levelView->draw(window);
    renderButtons(window);
    window.display();
}

void PlayingState::update() {
    level.tick(stopwatch.getDeltaTimeSeconds());
    stopwatch.tick();;
}

void PlayingState::handleEvent(const sf::Event &event) {
    if (event.type == sf::Event::KeyPressed) {
        switch (event.key.code)
        {
            case sf::Keyboard::Up:
                level.requestDirection(Direction::up); break;
            case sf::Keyboard::Down:
                level.requestDirection(Direction::down); break;
            case sf::Keyboard::Left:
                level.requestDirection(Direction::left); break;
            case sf::Keyboard::Right:
                level.requestDirection(Direction::right); break;
            default:
                return;
        }
    } else if (event.type == sf::Event::EventType::MouseButtonPressed) {
        clickButtons((float)event.mouseButton.x, (float)event.mouseButton.y);
    }
}