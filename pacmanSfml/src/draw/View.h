#ifndef PACMANSFML_VIEW_H
#define PACMANSFML_VIEW_H

#include "DrawAble.h"
#include <pacmanLogic/Observer.h>
#include "Camera.h"
#include <memory>

class View: public DrawAble, public Observer {
protected:
    std::shared_ptr<Camera> camera;
public:
    explicit View(const std::shared_ptr<Camera> &camera);
};


#endif //PACMANSFML_VIEW_H
