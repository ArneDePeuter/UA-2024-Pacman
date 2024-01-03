#include "../include/pacmanLogic/Subject.h"
#include <utility>

void Subject::notify(SubjectEvent event) {
    for (const std::shared_ptr<Observer> &observer: observers) {
        observer->handleEvent(event);
    }
}

void Subject::addObserver(std::shared_ptr<Observer> observer) {
    observers.push_front(std::move(observer));
}