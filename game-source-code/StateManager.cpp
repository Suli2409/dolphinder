#include "StateManager.h"

void StateManager::Context::setWindowContext(sf::RenderWindow& windowContext)
{
    Context::window = &windowContext;
}

void StateManager::setNextState(State *newState)
{
    nextState = newState;
}

void StateManager::changeState()
{
    if (nextState != nullptr){   
        if(currentState != nullptr){
            currentState->exit();
            delete currentState;
        } else {
            throw std::runtime_error("No current state to change from");
        }
        nextState->start();
        currentState = nextState;
        nextState = nullptr;
    }
}

StateManager StateManager::stateManager;
State *StateManager::currentState = nullptr;
State *StateManager::nextState = nullptr;
StateManager::StateManager() {}