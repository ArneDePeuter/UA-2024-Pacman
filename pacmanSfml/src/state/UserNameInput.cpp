#include "UserNameInput.h"
#include "../singleton/SFMLContainer.h"
#include "../singleton/Config.h"
#include <utility>
#include "PlayingState.h"

UserNameInput::UserNameInput(std::shared_ptr<StateManager> stateManager, const std::string &level)
: State(std::move(stateManager)), level(level) {
    Config &config = Config::getInstance();
    int screenWidth = config.getScreenWidth();
    int screenHeight = config.getScreenHeight();

    std::shared_ptr<sf::Texture> texture = SFMLContainer::getInstance().getUserNameTexture();
    sprite.setTexture(*texture);
    sf::Vector2u textureSize = texture->getSize();
    float scaleX = static_cast<float>(screenWidth) / textureSize.x;
    float scaleY = static_cast<float>(screenHeight) / textureSize.y;
    sprite.setScale(scaleX, scaleY);

    usernameText = SFMLContainer::getInstance().createText("              ", 16);
    usernameText.setFillColor(sf::Color::White);
    usernameText.setOrigin(usernameText.getGlobalBounds().getSize() / 2.f + usernameText.getLocalBounds().getPosition());
    usernameText.setPosition(screenWidth / 2.0f, screenHeight/ 2.0f);
}

void UserNameInput::handleKey(sf::Keyboard::Key key) {
    switch (key) {
        case sf::Keyboard::Escape:
            stateManager->pop(); break;
        case sf::Keyboard::Enter:
            stateManager->push(std::make_shared<PlayingState>(
                    this->stateManager,
                    level,
                    username
            )); return;
        default:
            if (isAlphanumeric(key) || key == sf::Keyboard::Space && username.size()<15) {
                char character;
                if (key == sf::Keyboard::Space) {
                    character = ' ';
                } else {
                    character = getCharacter(key);
                }
                username += character;
                usernameText.setString(username);
            } else if (key == sf::Keyboard::BackSpace && !username.empty()) {
                username.pop_back();
                usernameText.setString(username);
            }
    }
}

bool UserNameInput::isAlphanumeric(sf::Keyboard::Key key) {
    return (key >= sf::Keyboard::A && key <= sf::Keyboard::Z) ||
           (key >= sf::Keyboard::Num0 && key <= sf::Keyboard::Num9);
}

char UserNameInput::getCharacter(sf::Keyboard::Key key) {
    if (key >= sf::Keyboard::A && key <= sf::Keyboard::Z) {
        return static_cast<char>('A' + (key - sf::Keyboard::A));
    } else if (key >= sf::Keyboard::Num0 && key <= sf::Keyboard::Num9) {
        return static_cast<char>('0' + (key - sf::Keyboard::Num0));
    } else {
        return '\0';
    }
}

void UserNameInput::draw(sf::RenderTarget &target) {
    target.draw(sprite);
    target.draw(usernameText);
}