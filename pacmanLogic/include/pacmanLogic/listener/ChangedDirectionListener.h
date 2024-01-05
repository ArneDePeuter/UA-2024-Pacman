#ifndef PACMANLOGIC_CHANGEDDIRECTIONLISTENER_H
#define PACMANLOGIC_CHANGEDDIRECTIONLISTENER_H

#include "../enum/Direction.h"

class ChangedDirectionListener {
public:
    virtual bool onChangedDirection(Direction direction)=0;
};


#endif //PACMANLOGIC_CHANGEDDIRECTIONLISTENER_H
