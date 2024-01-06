#ifndef PACMANSFML_MODELVIEW_H
#define PACMANSFML_MODELVIEW_H

#include <SFML/Graphics.hpp>
#include "Camera.h"
#include "DrawAble.h"

class ModelView: public DrawAble {
protected:
    std::shared_ptr<Camera> camera;
    float worldX, worldY;
public:
    ModelView(std::shared_ptr<Camera> camera, float worldX, float worldY);
};


#endif //PACMANSFML_MODELVIEW_H
