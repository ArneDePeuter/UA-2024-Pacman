#ifndef PACMANSFML_STATEFACTORY_H
#define PACMANSFML_STATEFACTORY_H

#include "../state/State.h"
#include "./SFMLFactory.h"
#include <memory>

class StateFactory {
public:
    SFMLFactory sfmlFactory;
public:
    [[nodiscard]] std::unique_ptr<State> createMenuState(StateManager *stateManager) const;
};


#endif //PACMANSFML_STATEFACTORY_H
