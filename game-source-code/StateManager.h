#ifndef STATEMANAGER_H
#define STATEMANAGER_H
#include "GameState.h"

class StateManager
{
public:
    struct Context
        {
            void setWindowContext(sf::RenderWindow& windowContext);
            sf::RenderWindow* window;
        };
        
    Context context;
    static StateManager *get() { return &stateManager;};
    static void setNextState(GameState *newState);
    static void changeState();
    static GameState *currentState;
    static GameState *nextState;
private:
    static StateManager stateManager;
    StateManager();
};
#endif