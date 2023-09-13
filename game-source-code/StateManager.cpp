#include "StateManager.h"

void StateManager::Context::setWindowContext(sf::RenderWindow& windowContext)
{
    Context::window = &windowContext;
}

void StateManager::setNextState(GameState *newState)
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
GameState *StateManager::currentState = nullptr;
GameState *StateManager::nextState = nullptr;
StateManager::StateManager() {}