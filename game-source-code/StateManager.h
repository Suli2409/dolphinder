#ifndef STATEMANAGER_H
#define STATEMANAGER_H
#include "GameState.h"

class StateManager
{
public:
    static StateManager *get() { return &stateManager;};
    static void setNextState(GameState *newState) { nextState = newState; };
    static void changeState(){};
    static GameState *currentState;
    static GameState *nextState;
private:
    static StateManager stateManager;
    StateManager();
};
#endif