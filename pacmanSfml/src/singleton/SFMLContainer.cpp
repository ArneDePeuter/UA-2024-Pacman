#include "SFMLContainer.h"
#include "../exc/SpriteFactoryException.h"
#include "../exc/SpriteSheetOpenError.h"

#include <iostream>

void SFMLContainer::load(const std::string &spriteSheet) {
    if (!spriteSheetImage.loadFromFile(spriteSheet)) {
        throw SpriteSheetOpenError(spriteSheet);
    }

    int pacRow = 17;
    pacmanAnimations[PacmanView::AnimationName::up] = {
             loadTexture(pacRow, 9),
             loadTexture(pacRow, 10),
             loadTexture(pacRow, 11),
             loadTexture(pacRow, 10)
    };
    pacmanAnimations[PacmanView::AnimationName::down] = {
            loadTexture(pacRow, 3),
            loadTexture(pacRow, 4),
            loadTexture(pacRow, 5),
            loadTexture(pacRow, 4)
    };
    pacmanAnimations[PacmanView::AnimationName::left] = {
            loadTexture(pacRow, 6),
            loadTexture(pacRow, 7),
            loadTexture(pacRow, 8),
            loadTexture(pacRow, 7)
    };
    pacmanAnimations[PacmanView::AnimationName::right] = {
            loadTexture(pacRow, 0),
            loadTexture(pacRow, 1),
            loadTexture(pacRow, 2),
            loadTexture(pacRow, 1)
    };
    pacmanAnimations[PacmanView::AnimationName::none] = {
            loadTexture(pacRow, 0),
    };

    blinkyTexture = loadTexture(13,0);
    dotTexture = loadTexture(8, 5);
    powerDotTexture = loadTexture(8, 6);
}

SFMLContainer &SFMLContainer::getInstance() {
    static SFMLContainer instance;
    return instance;
}

const sf::Texture &SFMLContainer::getBlinkyTexture() const {
    return blinkyTexture;
}

const sf::Texture &SFMLContainer::getDotTexture() const {
    return dotTexture;
}

const sf::Texture &SFMLContainer::getPowerDotTexture() const {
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

const std::unordered_map<int, std::vector<sf::Texture>> &SFMLContainer::getPacmanAnimations() const {
    return pacmanAnimations;
}
