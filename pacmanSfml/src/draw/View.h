#ifndef PACMANSFML_VIEW_H
#define PACMANSFML_VIEW_H

#include "DrawAble.h"
#include <pacmanLogic/Observer.h>

class View: public DrawAble, public Observer {
public:
    View() = default;
};


#endif //PACMANSFML_VIEW_H
