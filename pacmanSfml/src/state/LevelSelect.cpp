#include "LevelSelect.h"
#include "../singleton/SFMLContainer.h"
#include "../singleton/Config.h"
#include <utility>
#include <filesystem>
#include "UserNameInput.h"

LevelSelect::LevelSelect(std::shared_ptr<StateManager> stateManager)
: State(std::move(stateManager)), currentFile(0) {
    Config &config = Config::getInstance();
    int screenWidth = config.getScreenWidth();
    int screenHeight = config.getScreenHeight();

    for (const auto& entry : std::filesystem::directory_iterator(config.getAssetsFolder() + "/levels")) {
        if (std::filesystem::is_regular_file(entry.path())) {
            filenames.push_back(entry.path().stem());
            paths.push_back(entry.path());
        }
    }

    std::shared_ptr<sf::Texture> texture = SFMLContainer::getInstance().getLeaderBoardTexture();
    sprite.setTexture(*texture);
    sf::Vector2u textureSize = texture->getSize();
    float scaleX = static_cast<float>(screenWidth) / textureSize.x;
    float scaleY = static_cast<float>(screenHeight) / textureSize.y;
    sprite.setScale(scaleX, scaleY);

    fileText = SFMLContainer::getInstance().createText(filenames[currentFile], 16);
    fileText.setFillColor(sf::Color::White);
    sf::FloatRect textBounds = fileText.getLocalBounds();
    fileText.setOrigin(textBounds.left + textBounds.width / 2.0f, textBounds.top + textBounds.height / 2.0f);
    fileText.setPosition(screenWidth / 2.0f, screenHeight/ 2.0f);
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
            fileText.setString(filenames[currentFile]);
            break;
        case sf::Keyboard::D:
        case sf::Keyboard::Right:
            if (filenames.empty() || filenames.size() == 1) return;
            currentFile++;
            if (currentFile > filenames.size() - 1) {
                currentFile = 0;
            }
            fileText.setString(filenames[currentFile]);
            break;
        case sf::Keyboard::BackSpace:
            stateManager->pop(); return;
        case sf::Keyboard::Enter:
        case sf::Keyboard::Space:
            stateManager->push(std::make_shared<UserNameInput>(
                    this->stateManager,
                    paths[currentFile]
            )); return;
        default:
            return;
    }
}

void LevelSelect::draw(sf::RenderTarget &target) {
    target.draw(sprite);
    target.draw(fileText);
}