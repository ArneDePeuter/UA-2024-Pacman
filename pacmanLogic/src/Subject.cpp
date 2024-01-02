#include "../include/pacmanLogic/Subject.h"

void Subject::notify(SubjectEvent event) {
    for (const std::shared_ptr<Observer> &observer: observers) {
        observer->handleEvent(event);
    }
}

void Subject::addObserver(const std::shared_ptr<Observer> &observer) {
    observers.push_front(observer);
}