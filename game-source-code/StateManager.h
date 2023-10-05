#ifndef STATEMANAGER_H
#define STATEMANAGER_H
#include "State.h"
#include <memory>

class StateManager
{
public:
    typedef std::shared_ptr<State> statePtr;
    struct Context
        {
            void setWindowContext(sf::RenderWindow& windowContext);
            sf::RenderWindow* window;
        };
        
    Context context;
    static StateManager *get() { return &stateManager;};
    static void setNextState(statePtr newState);
    static void changeState();
    static statePtr currentState;
    static statePtr nextState;
private:
    static StateManager stateManager;
    StateManager();
};
#endif