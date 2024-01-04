#include "SFMLContainer.h"
#include "../exc/SpriteFactoryException.h"
#include "../exc/SpriteSheetOpenError.h"

#include <iostream>

void SFMLContainer::load(const std::string &spriteSheet) {
    if (!spriteSheetImage.loadFromFile(spriteSheet)) {
        throw SpriteSheetOpenError(spriteSheet);
    }

    pacmanAnimations[PacmanView::AnimationName::up] = {
         loadTexture(0, 0)
    };
    pacmanAnimations[PacmanView::AnimationName::down] = {
            loadTexture(1, 0)
    };
    pacmanAnimations[PacmanView::AnimationName::left] = {
            loadTexture(2, 0)
    };
    pacmanAnimations[PacmanView::AnimationName::right] = {
            loadTexture(3, 0)
    };
    pacmanAnimations[PacmanView::AnimationName::none] = {
            loadTexture(1, 0),
            loadTexture(2, 0),
            loadTexture(3, 0),
            loadTexture(4, 0),
            loadTexture(5, 0)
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
