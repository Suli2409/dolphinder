#ifndef STATE_H
#define STATE_H
#include <SFML/Graphics.hpp>
#include <memory>
#include "StateManager.h"
#include "AniSprite.h"
#include "AniText.h"

class State
{
public:
    /// @brief Start the State
    /// @return True if successful start, false otherwise
    virtual bool start() = 0;

    /// @brief Exit the State, handle closing
    /// @return True if successful close, false otherwise
    virtual bool exit() = 0;

    /// @brief Process sf::Events, not-including events specific to User key Inputs
    /// @param event
    virtual void handleEvents(sf::Event& event) = 0;

    /// @brief Process User key inputs, for both pressed and released cases
    /// @param key
    /// @param state True if pressed, False if Released
    virtual void handleInputs(sf::Keyboard::Key key, bool state) = 0;

    /// @brief Process time dependant functions
    /// @details Processes functions and passes through a time-delta for fixed time-step/consistent time-based behaviour
    /// @param dt Current update time-delta
    virtual void update(sf::Time dt) = 0;

    /// @brief Process Rendering behaviour
    /// @details Process Rendering behaviour. This function is not responsible for window clearing and displaying.
    virtual void render() = 0;
    virtual ~State(){};
};
#endif

/// @class State
/// @brief Pure virtual, Base class handled by StateManager to generalise State Processing
