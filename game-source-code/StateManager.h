#ifndef STATEMANAGER_H
#define STATEMANAGER_H
#include "State.h"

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
    static void setNextState(State *newState);
    static void changeState();
    static State *currentState;
    static State *nextState;
private:
    static StateManager stateManager;
    StateManager();
};
#endif