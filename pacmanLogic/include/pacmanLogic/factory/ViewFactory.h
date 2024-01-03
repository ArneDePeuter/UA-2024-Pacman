#ifndef PACMANSFMLLIBRARY_VIEWFACTORY_H
#define PACMANSFMLLIBRARY_VIEWFACTORY_H

#include "../model/Pacman.h"
#include "../model/Blinky.h"
#include "../model/Dot.h"
#include "../model/PowerDot.h"
#include "../model/PathNode.h"

class ViewFactory {
public:
    virtual void createPacmanView(std::shared_ptr<Pacman> pacman)=0;
    virtual void createBlinkyView(std::shared_ptr<Blinky> blinky)=0;
    virtual void createDotView(std::shared_ptr<Dot> dot)=0;
    virtual void createPowerDotView(std::shared_ptr<PowerDot> powerDot)=0;
    virtual void createPathNodeView(std::shared_ptr<PathNode> pathNode)=0;
};


#endif //PACMANSFMLLIBRARY_VIEWFACTORY_H
