#include "SFMLFactory.h"
#include "../exc/FactoryException.h"

SFMLFactory::SFMLFactory(const std::string &sfmlFolder) {
    if (!arial.loadFromFile(sfmlFolder + "/arial.ttf")) {
        throw FactoryException(sfmlFolder + "/arial.ttf");
    }

    if (!pacmanTexture.loadFromFile(sfmlFolder + "/sprites/pacman.png")) {
        throw FactoryException(sfmlFolder + "/sprites/pacman.png");
    }
}

Button SFMLFactory::createButton(float x, float y, float width, float height, const std::string &textString, const std::function<void()>& pressFunction) const {
    sf::RectangleShape rect(sf::Vector2f((float)width, (float)height));
    rect.setPosition((float)x, (float)y);
    rect.setFillColor(sf::Color::White);

    sf::Text text(textString, arial);
    text.setOrigin(text.getGlobalBounds().getSize() / 2.f + text.getLocalBounds().getPosition());
    text.setFillColor(sf::Color::Black);
    text.setPosition(rect.getPosition() + (rect.getSize() / 2.f));

    return {rect, text, pressFunction};
}

void SFMLFactory::newLevel() {
    levelView = std::make_shared<LevelView>();
}

const std::shared_ptr<LevelView> &SFMLFactory::getLevelView() const {
    return levelView;
}

void SFMLFactory::createPacmanView(const std::shared_ptr<Pacman> &pacman) {
    std::shared_ptr<PacmanView> pacmanView = std::make_shared<PacmanView>(pacmanTexture, pacman);
    pacman->addObserver(pacmanView);
    levelView->setPacmanView(pacmanView);
}

void SFMLFactory::createBlinkyView(const std::shared_ptr<Blinky> &blinky) {}
void SFMLFactory::createDotView(const std::shared_ptr<Dot> &dot) {}
void SFMLFactory::createPowerDotView(const std::shared_ptr<PowerDot> &powerDot) {}
void SFMLFactory::createPathNodeView(const std::shared_ptr<PathNode> &pathNode) {}


