#ifndef PACMANLOGIC_CHANGEDGHOSTSTATELISTENER_H
#define PACMANLOGIC_CHANGEDGHOSTSTATELISTENER_H

#include "../enum/GhostState.h"

class ChangedGhostStateListener {
public:
    virtual bool onChangedGhostState(GhostState state)=0;
};


#endif //PACMANLOGIC_CHANGEDGHOSTSTATELISTENER_H
