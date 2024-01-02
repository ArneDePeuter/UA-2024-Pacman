#ifndef PACMANSFML_DRAWABLE_H
#define PACMANSFML_DRAWABLE_H

#include <SFML/Graphics.hpp>

class DrawAble {
public:
    DrawAble() = default;
public:
    virtual void draw(sf::RenderWindow &window)=0;
};


#endif //PACMANSFML_DRAWABLE_H
