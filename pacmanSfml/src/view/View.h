#ifndef PACMANSFML_VIEW_H
#define PACMANSFML_VIEW_H

#include <SFML/Graphics.hpp>

class View {
public:
    View() = default;
public:
    virtual void draw(sf::RenderWindow &window)=0;
};


#endif //PACMANSFML_VIEW_H
