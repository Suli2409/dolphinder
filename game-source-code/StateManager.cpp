#include "StateManager.h"

void StateManager::setNextState(GameState *newState)
{
    nextState = newState;
}

void StateManager::changeState()
{
    if (nextState != NULL)
    {
        currentState->exit();
        delete currentState;
        nextState->start();
        currentState = nextState;
        nextState = NULL;
    }
}

StateManager StateManager::stateManager;
GameState *StateManager::currentState = NULL;
GameState *StateManager::nextState = NULL;
StateManager::StateManager() {}