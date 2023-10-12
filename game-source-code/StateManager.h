#ifndef STATEMANAGER_H
#define STATEMANAGER_H
#include "State.h"
#include <memory>

class StateManager
{
public:
    /// @brief A shared pointer type for State objects.
    typedef std::shared_ptr<State> statePtr;
    /// @struct Context
    /// @brief Represents the context of the state manager, including the window reference.
    struct Context
        {
        /// @brief Sets the window context for the state manager.
        /// @param windowContext A reference to the SFML RenderWindow.
            void setWindowContext(sf::RenderWindow& windowContext);
        /// A raw pointer to the SFML RenderWindow.
            sf::RenderWindow* window;
        };
    /// The context of the state manager.
    Context context;
    /// @brief Gets the instance of the StateManager (Singleton pattern).
    /// @return A pointer to the StateManager instance.
    static StateManager *get() { return &stateManager;};

    /// @brief Sets the next state to transition to.
    /// @param newState The new state to set as the next state.
    void setNextState(statePtr newState);

    /// @brief Applies a State transition, changing the current State to the next State.
    void changeState();
    /// @brief Gets the reference to the current state.
    /// @return A reference to the current state.
    statePtr& getCurrentState();
private:
    static StateManager stateManager;
    statePtr currentState = nullptr;
    statePtr nextState = nullptr;

    /// @brief Private constructor to enforce Singleton pattern.
    StateManager();
};
#endif

/// @class StateManager
/// @brief A Singleton object that manages the state of the application by safely starting and exiting a state and seamlessly switching.
/// 
/// The StateManager class is responsible for handling different states of the application