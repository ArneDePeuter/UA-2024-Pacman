#include "LeaderBoardState.h"
#include "../singleton/SFMLContainer.h"
#include "../singleton/Config.h"
#include <utility>
#include <sstream>
#include <iomanip>
#include <iostream>

LeaderBoardState::LeaderBoardState(std::shared_ptr<StateManager> stateManager)
: State(std::move(stateManager)), currentLevel(0) {
    Config &config = Config::getInstance();
    int screenWidth = config.getScreenWidth();
    int screenHeight = config.getScreenHeight();

    std::shared_ptr<sf::Texture> texture = SFMLContainer::getInstance().getLeaderBoardTexture();
    sprite.setTexture(*texture);
    sf::Vector2u textureSize = texture->getSize();
    float scaleX = static_cast<float>(screenWidth) / textureSize.x;
    float scaleY = static_cast<float>(screenHeight) / textureSize.y;
    sprite.setScale(scaleX, scaleY);

    Leaderboard &leaderboard = Leaderboard::getInstance();
    levels = leaderboard.getLevels();
    if (levels.empty()) return;

    top5 = leaderboard.getTopN(levels[currentLevel], 5);
    setTexts();
}

void LeaderBoardState::handleKey(sf::Keyboard::Key key) {
    switch (key) {
        case sf::Keyboard::A:
        case sf::Keyboard::Left:
            if (levels.empty() || levels.size() == 1) return;
            currentLevel--;
            if (currentLevel < 0) {
                currentLevel = (int)levels.size() - 1;
            }
            break;
        case sf::Keyboard::D:
        case sf::Keyboard::Right:
            if (levels.empty() || levels.size() == 1) return;
            currentLevel++;
            if (currentLevel > levels.size() - 1) {
                currentLevel = 0;
            }
            break;
        case sf::Keyboard::BackSpace:
            stateManager->pop(); return;
        default:
            return;
    }
    top5 = Leaderboard::getInstance().getTopN(levels[currentLevel], 5);
    setTexts();
}

void LeaderBoardState::setTexts() {
    Config &config = Config::getInstance();
    int screenWidth = config.getScreenWidth();
    int screenHeight = config.getScreenHeight();

    int nameWidth = 10;
    int pointWidth = 10;

    std::vector<std::string> strings = {levels[currentLevel]};
    for (size_t i = 1; i < top5.size(); ++i) {
        const auto& dataPoint = top5[i];
        std::stringstream ss;
        ss << std::fixed << std::left << std::setw(nameWidth) << dataPoint.getPlayer() << std::right << std::setw(pointWidth) << std::setprecision(2) << dataPoint.getPoints();
        strings.push_back(ss.str());
    }

    texts = {};
    float totalHeight = 6 * 30.0f;
    float startY = (screenHeight - totalHeight) / 2.0f;
    float spacing = totalHeight / 5;

    int i = 0;
    for (const std::string &string: strings) {
        sf::Text text = SFMLContainer::getInstance().createText(string, 30);
        text.setFillColor(sf::Color::White);
        sf::FloatRect textBounds = text.getLocalBounds();
        text.setOrigin(textBounds.left + textBounds.width / 2.0f, textBounds.top + textBounds.height / 2.0f);
        text.setPosition(screenWidth / 2.0f, startY + i * spacing);
        texts.push_back(text);
        i++;
    }
}

void LeaderBoardState::draw(sf::RenderTarget &target) {
    target.draw(sprite);

    for (const auto &text: texts) {
        target.draw(text);
    }
}