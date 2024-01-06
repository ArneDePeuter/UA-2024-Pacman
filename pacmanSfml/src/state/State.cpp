#include "State.h"
#include <utility>
#include "../singleton/SFMLContainer.h"

State::State(std::shared_ptr<StateManager> stateManager): stateManager(std::move(stateManager)) {}

void State::update(float deltaTimeSeconds) {}
void State::updateAnimations(float deltaTimeSeconds) {}

