#include "StateManager.h"

StateManager StateManager::stateManager;
GameState *StateManager::currentState = NULL;
GameState *StateManager::nextState = NULL;
StateManager::StateManager(){}