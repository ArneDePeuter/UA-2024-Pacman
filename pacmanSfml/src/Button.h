#ifndef PACMANSFMLLIBRARY_BUTTON_H
#define PACMANSFMLLIBRARY_BUTTON_H

#include <SFML/Graphics.hpp>

class Button {
    sf::RectangleShape rect;
    sf::Text text;
    std::function<void()> pressFunction;
public:
    Button(const sf::RectangleShape &rect, const sf::Text &text, const std::function<void()> &pressFunction);
public:
    [[nodiscard]] bool isPressed(float x, float y) const;
    void press() const;
    void draw(sf::RenderWindow &window) const;
};

#endif //PACMANSFMLLIBRARY_BUTTON_H
