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
    void setNextState(statePtr newState);
    void changeState();
    statePtr& getCurrentState();
private:
    static StateManager stateManager;
    statePtr currentState = nullptr;
    statePtr nextState = nullptr;
    StateManager();
};
#endif