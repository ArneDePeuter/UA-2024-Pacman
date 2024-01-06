#ifndef PACMANSFMLLIBRARY_VIEWFACTORY_H
#define PACMANSFMLLIBRARY_VIEWFACTORY_H

#include "../model/Pacman.h"
#include "../model/Blinky.h"
#include "../model/Dot.h"
#include "../model/PowerDot.h"
#include "../model/PathNode.h"

class ViewFactory {
public:
    virtual void createPacmanView(Pacman &pacman)=0;
    virtual void createBlinkyView(Blinky &blinky)=0;
    virtual void createDotView(Dot &dot)=0;
    virtual void createPowerDotView(PowerDot &powerDot)=0;
    virtual void createPathNodeView(PathNode &pathNode)=0;
};


#endif //PACMANSFMLLIBRARY_VIEWFACTORY_H
