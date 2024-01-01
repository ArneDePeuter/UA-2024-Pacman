#ifndef PACMANSFML_STATEFACTORY_H
#define PACMANSFML_STATEFACTORY_H

#include "../state/State.h"
#include "./SFMLFactory.h"
#include <memory>

class StateFactory {
public:
    SFMLFactory sfmlFactory;
    int screenWidth;
    int screenHeight;
public:
    explicit StateFactory(const SFMLFactory &sfmlFactory, int screenWidth, int screenHeight);
public:
    [[nodiscard]] std::shared_ptr<State> createMenuState(StateManager *stateManager) const;
};


#endif //PACMANSFML_STATEFACTORY_H
