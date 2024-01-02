#ifndef PACMANSFML_SPRITEVIEW_H
#define PACMANSFML_SPRITEVIEW_H

#include <pacmanLogic/model/Model.h>
#include <pacmanLogic/Observer.h>
#include <SFML/Graphics.hpp>
#include "View.h"

class SpriteView: public Observer, public View {
protected:
    sf::Sprite sprite;
public:
    SpriteView() = default;
public:
    void move(float worldX, float worldY);
    void setTexture(const sf::Texture& texture);
};


#endif //PACMANSFML_SPRITEVIEW_H
