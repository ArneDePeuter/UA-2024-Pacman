#include "SFMLContainer.h"
#include "../exc/FactoryException.h"

#include <iostream>

SFMLData::SFMLData(const std::string &sfmlFolder) {
    if (!font.loadFromFile(sfmlFolder + "/font.ttf")) {
        throw FactoryException(sfmlFolder + "/font.ttf");
    }

    if (!pacmanTexture.loadFromFile(sfmlFolder + "/sprites/pacman.png")) {
        throw FactoryException(sfmlFolder + "/sprites/pacman.png");
    }

    if (!blinkyTexture.loadFromFile(sfmlFolder + "/sprites/blinky.png")) {
        throw FactoryException(sfmlFolder + "/sprites/blinky.png");
    }

    if (!dotTexture.loadFromFile(sfmlFolder + "/sprites/dot.png")) {
        throw FactoryException(sfmlFolder + "/sprites/dot.png");
    }

    if (!powerDotTexture.loadFromFile(sfmlFolder + "/sprites/powerdot.png")) {
        throw FactoryException(sfmlFolder + "/sprites/powerdot.png");
    }
}

void SFMLContainer::setTargetFolder(const std::string &newTargetFolder) {
    targetFolder = newTargetFolder;
    if (data.find(targetFolder) == data.end()) {
        data[targetFolder] = SFMLData(newTargetFolder);
    }
}

SFMLContainer &SFMLContainer::getInstance() {
    static SFMLContainer instance;
    return instance;
}

const sf::Font &SFMLContainer::getFont() {
    return data.at(targetFolder).font;
}

const sf::Texture &SFMLContainer::getPacmanTexture() {
    return data.at(targetFolder).pacmanTexture;
}

const sf::Texture &SFMLContainer::getBlinkyTexture() {
    return data.at(targetFolder).blinkyTexture;
}

const sf::Texture &SFMLContainer::getDotTexture() {
    return data.at(targetFolder).dotTexture;
}

const sf::Texture &SFMLContainer::getPowerDotTexture() {
    return data.at(targetFolder).powerDotTexture;
}
