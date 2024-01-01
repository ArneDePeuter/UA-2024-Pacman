#include "SFMLFactory.h"
#include "../exc/FactoryException.h"

SFMLFactory::SFMLFactory(const std::string &sfmlFolder) {
    if (!arial.loadFromFile(sfmlFolder + "/arial.ttf")) {
        throw FactoryException(sfmlFolder + "/arial.ttf");
    }
}

#include <iostream>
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
