#include "StateManager.h"

void StateManager::Context::setWindowContext(sf::RenderWindow& windowContext)
{
    Context::window = &windowContext;
}

void StateManager::setNextState(statePtr newState)
{
    nextState = newState;
}

void StateManager::changeState()
{
    if (nextState != nullptr){
        if(currentState != nullptr){
            getCurrentState()->exit();
        }
        nextState->start();
        currentState = nextState;
        nextState = nullptr;
    }
}

StateManager::statePtr& StateManager::getCurrentState()
{
    if(currentState != nullptr){
        return currentState;
    } else {
        throw std::runtime_error("No state currently initialized");
    }
}

StateManager StateManager::stateManager;
StateManager::StateManager() {}