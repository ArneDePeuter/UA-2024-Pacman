#ifndef PACMANSFMLLIBRARY_SUBJECT_H
#define PACMANSFMLLIBRARY_SUBJECT_H

#include "Observer.h"
#include <forward_list>
#include "./enum/SubjectEvent.h"

class Subject {
private:
    std::forward_list<std::shared_ptr<Observer>> observers;
public:
    /**
     * notify all observers of a given event
     * @param event
     */
    void notify(SubjectEvent event);
    /**
     * add an observer
     * @param observer
     */
    void addObserver(const std::shared_ptr<Observer> &observer);
};


#endif //PACMANSFMLLIBRARY_SUBJECT_H
