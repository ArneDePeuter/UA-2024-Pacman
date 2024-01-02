#ifndef PACMANSFMLLIBRARY_VIEWFACTORY_H
#define PACMANSFMLLIBRARY_VIEWFACTORY_H

#include "../model/Pacman.h"
#include "../model/Blinky.h"
#include "../model/Dot.h"
#include "../model/PowerDot.h"
#include "../model/PathNode.h"

class ViewFactory {
public:
    virtual void createPacmanView(const std::shared_ptr<Pacman> &pacman)=0;
    virtual void createBlinkyView(const std::shared_ptr<Blinky> &blinky)=0;
    virtual void createDotView(const std::shared_ptr<Dot> &dot)=0;
    virtual void createPowerDotView(const std::shared_ptr<PowerDot> &powerDot)=0;
    virtual void createPathNodeView(const std::shared_ptr<PathNode> &pathNode)=0;
};


#endif //PACMANSFMLLIBRARY_VIEWFACTORY_H
