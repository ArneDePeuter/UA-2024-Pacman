#include "LevelSelect.h"
#include "../singleton/SFMLContainer.h"
#include "../singleton/Config.h"
#include <utility>
#include <sstream>
#include <iomanip>

LevelSelect::LevelSelect(std::shared_ptr<StateManager> stateManager, const std::string &levelFolder)
: State(std::move(stateManager)), currentFile(0) {
    Config &config = Config::getInstance();
    int screenWidth = config.getScreenWidth();
    int screenHeight = config.getScreenHeight();

    std::shared_ptr<sf::Texture> texture = SFMLContainer::getInstance().getLeaderBoardTexture();
    sprite.setTexture(*texture);
    sf::Vector2u textureSize = texture->getSize();
    float scaleX = static_cast<float>(screenWidth) / textureSize.x;
    float scaleY = static_cast<float>(screenHeight) / textureSize.y;
    sprite.setScale(scaleX, scaleY);
}

void LevelSelect::handleKey(sf::Keyboard::Key key) {
    switch (key) {
        case sf::Keyboard::A:
        case sf::Keyboard::Left:
            if (filenames.empty() || filenames.size() == 1) return;
            currentFile--;
            if (currentFile < 0) {
                currentFile = (int)filenames.size() - 1;
            }
            break;
        case sf::Keyboard::D:
        case sf::Keyboard::Right:
            if (filenames.empty() || filenames.size() == 1) return;
            currentFile++;
            if (currentFile > filenames.size() - 1) {
                currentFile = 0;
            }
            break;
        case sf::Keyboard::BackSpace:
            stateManager->pop(); return;
        case sf::Keyboard::Enter:
            stateManager->push(nullptr); return;
        default:
            return;
    }
}

void LevelSelect::draw(sf::RenderTarget &target) {
    target.draw(sprite);
    target.draw(fileText);
}