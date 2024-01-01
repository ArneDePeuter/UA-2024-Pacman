#ifndef PACMANSFMLLIBRARY_OBSERVER_H
#define PACMANSFMLLIBRARY_OBSERVER_H

#include "./enum/SubjectEvent.h"

class Observer {
public:
    virtual void handleEvent(SubjectEvent event)=0;
};


#endif //PACMANSFMLLIBRARY_OBSERVER_H
