#ifndef PACMANSFML_MODELVIEW_H
#define PACMANSFML_MODELVIEW_H

#include <SFML/Graphics.hpp>
#include "Camera.h"

class ModelView {
protected:
    std::shared_ptr<Camera> camera;
    float worldX, worldY;
public:
    ModelView(const std::shared_ptr<Camera> &camera, float worldX, float worldY);
public:
    virtual void draw(sf::RenderTarget &target)=0;
};


#endif //PACMANSFML_MODELVIEW_H
