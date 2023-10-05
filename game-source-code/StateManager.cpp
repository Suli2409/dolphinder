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
            currentState->exit();
        } else {
            throw std::runtime_error("No current state to change from");
        }
        nextState->start();
        currentState = nextState;
        nextState = nullptr;
    }
}

StateManager StateManager::stateManager;
std::shared_ptr<State> StateManager::currentState = nullptr;
std::shared_ptr<State> StateManager::nextState = nullptr;
StateManager::StateManager() {}