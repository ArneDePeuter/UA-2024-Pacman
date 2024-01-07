#include "SFMLContainer.h"
#include "../exc/SpriteFactoryException.h"
#include "../exc/SFMLOpenError.h"
#include <iostream>
#include <pacmanLogic/enum/Direction.h>
#include <pacmanLogic/enum/GhostState.h>
#include "../draw/GhostView.h"

void SFMLContainer::load(const std::string &assets) {
    if (!spriteSheetImage.loadFromFile(assets + "/sprites.png")) {
        throw SFMLOpenError(assets + "/sprites.png");
    }

    if (!pacFont.loadFromFile(assets + "/pacfont.ttf")) {
        throw SFMLOpenError(assets + "/pacfont.ttf");
    }

    victoryTexture = std::make_shared<sf::Texture>();
    if (!victoryTexture->loadFromFile(assets + "/ui/victory.png")) {
        throw SFMLOpenError(assets + "/ui/victory.png");
    }

    usernameTexture = std::make_shared<sf::Texture>();
    if (!usernameTexture->loadFromFile(assets + "/ui/username.png")) {
        throw SFMLOpenError(assets + "/ui/username.png");
    }

    levelSelectTexture = std::make_shared<sf::Texture>();
    if (!levelSelectTexture->loadFromFile(assets + "/ui/levelselect.png")) {
        throw SFMLOpenError(assets + "/ui/levelselect.png");
    }

    leaderBoardTexture = std::make_shared<sf::Texture>();
    if (!leaderBoardTexture->loadFromFile(assets + "/ui/leaderboard.png")) {
        throw SFMLOpenError(assets + "/ui/leaderboard.png");
    }

    lossTexture = std::make_shared<sf::Texture>();
    if (!lossTexture->loadFromFile(assets + "/ui/loss.png")) {
        throw SFMLOpenError(assets + "/ui/loss.png");
    }

    playTexture = std::make_shared<sf::Texture>();
    if (!playTexture->loadFromFile(assets + "/ui/play.png")) {
        throw SFMLOpenError(assets + "/ui/play.png");
    }

    int pacRow = 17;
    pacmanAnimations = std::make_shared<std::unordered_map<int, std::vector<sf::Texture>>>();
    (*pacmanAnimations)[(int)Direction::up] = {
             loadTexture(pacRow, 9),
             loadTexture(pacRow, 10),
             loadTexture(pacRow, 11),
             loadTexture(pacRow, 10)
    };
    (*pacmanAnimations)[(int)Direction::down] = {
            loadTexture(pacRow, 3),
            loadTexture(pacRow, 4),
            loadTexture(pacRow, 5),
            loadTexture(pacRow, 4)
    };
    (*pacmanAnimations)[(int)Direction::left] = {
            loadTexture(pacRow, 6),
            loadTexture(pacRow, 7),
            loadTexture(pacRow, 8),
            loadTexture(pacRow, 7)
    };
    (*pacmanAnimations)[(int)Direction::right] = {
            loadTexture(pacRow, 0),
            loadTexture(pacRow, 1),
            loadTexture(pacRow, 2),
            loadTexture(pacRow, 1)
    };
    (*pacmanAnimations)[(int)Direction::none] = {
            loadTexture(pacRow, 0),
    };

    blinkyAnimations = std::make_shared<std::unordered_map<int, std::vector<sf::Texture>>>();
    (*blinkyAnimations)[GhostView::animHash(Direction::none, GhostState::feared)] = {
            loadTexture(0, 11),
            loadTexture(0, 12)
    };
    (*blinkyAnimations)[GhostView::animHash(Direction::none, GhostState::frozen)] = {
            loadTexture(1, 11),
            loadTexture(1, 12)
    };
    (*blinkyAnimations)[GhostView::animHash(Direction::up, GhostState::chase)] = {
            loadTexture(0, 6),
            loadTexture(0, 7)
    };
    (*blinkyAnimations)[GhostView::animHash(Direction::down, GhostState::chase)] = {
            loadTexture(0, 2),
            loadTexture(0, 3)
    };
    (*blinkyAnimations)[GhostView::animHash(Direction::left, GhostState::chase)] = {
            loadTexture(0, 4),
            loadTexture(0, 5)
    };
    (*blinkyAnimations)[GhostView::animHash(Direction::right, GhostState::chase)] = {
            loadTexture(0, 0),
            loadTexture(0, 1)
    };
    (*blinkyAnimations)[GhostView::animHash(Direction::none, GhostState::chase)] = {
            loadTexture(0, 6),
            loadTexture(0, 7)
    };
    (*blinkyAnimations)[GhostView::animHash(Direction::up, GhostState::killed)] = {
            loadTexture(6, 8)
    };
    (*blinkyAnimations)[GhostView::animHash(Direction::down, GhostState::killed)] = {
            loadTexture(6, 6)
    };
    (*blinkyAnimations)[GhostView::animHash(Direction::left, GhostState::killed)] = {
            loadTexture(6, 7)
    };
    (*blinkyAnimations)[GhostView::animHash(Direction::right, GhostState::killed)] = {
            loadTexture(6, 5)
    };
    (*blinkyAnimations)[GhostView::animHash(Direction::none, GhostState::killed)] = {
            loadTexture(6, 6)
    };

    dotTexture = std::make_shared<sf::Texture>(loadTexture(8, 5));
    powerDotTexture = std::make_shared<sf::Texture>(loadTexture(8, 6));

    mainTextures = std::make_shared<std::vector<sf::Texture>>(loadFolder(assets + "/ui/mainMenu"));
    pausedTextures = std::make_shared<std::vector<sf::Texture>>(loadFolder(assets + "/ui/paused"));
}

SFMLContainer &SFMLContainer::getInstance() {
    static SFMLContainer instance;
    return instance;
}

std::shared_ptr<std::unordered_map<int, std::vector<sf::Texture>>> SFMLContainer::getBlinkyAnimations() const {
    return blinkyAnimations;
}

std::shared_ptr<sf::Texture> SFMLContainer::getDotTexture() const {
    return dotTexture;
}

std::shared_ptr<sf::Texture> SFMLContainer::getPowerDotTexture() const {
    return powerDotTexture;
}

sf::Texture SFMLContainer::loadTexture(int row, int col) {
    int cellSize = 50;
    sf::Texture t;
    if (!t.loadFromImage(spriteSheetImage, sf::IntRect(row * cellSize + 1, col * cellSize + 2, 36, 36))) {
        throw SpriteFactoryException(row, col);
    }
    return t;
}

std::shared_ptr<std::unordered_map<int, std::vector<sf::Texture>>> SFMLContainer::getPacmanAnimations() const {
    return pacmanAnimations;
}

std::shared_ptr<std::vector<sf::Texture>> SFMLContainer::getMainTextures() const {
    return mainTextures;
}

#include <filesystem>
std::vector<sf::Texture> SFMLContainer::loadFolder(const std::string &folder) {
    std::vector<sf::Texture> textures;
    std::vector<std::string> filenames;
    for (const auto &file: std::filesystem::directory_iterator(folder)) {
        const std::string extension = file.path().extension().string();
        if (extension == ".png" || extension == ".jpg" || extension == ".jpeg" || extension == ".bmp") {
            filenames.push_back(file.path().string());
        }
    }

    std::sort(filenames.begin(), filenames.end());
    for (const auto &file: filenames) {
        sf::Texture newTexture;
        if (!newTexture.loadFromFile(file)) {
            throw SFMLOpenError(file);
        }
        textures.push_back(newTexture);
    }
    return textures;
}

sf::Text SFMLContainer::createText(const std::string &text, int size) const {
    return {text, pacFont, (unsigned int)size};
}

std::shared_ptr<sf::Texture> SFMLContainer::getVictoryTexture() const {
    return victoryTexture;
}

std::shared_ptr<sf::Texture> SFMLContainer::getLeaderBoardTexture() const {
    return leaderBoardTexture;
}

std::shared_ptr<sf::Texture> SFMLContainer::getLossTexture() const {
    return lossTexture;
}

std::shared_ptr<sf::Texture> SFMLContainer::getPlayTexture() const {
    return playTexture;
}

std::shared_ptr<sf::Texture> SFMLContainer::getUserNameTexture() const {
    return usernameTexture;
}

std::shared_ptr<sf::Texture> SFMLContainer::getLevelSelectTexture() const {
    return levelSelectTexture;
}

std::shared_ptr<std::vector<sf::Texture>> SFMLContainer::getPausedTextures() const {
    return pausedTextures;
}