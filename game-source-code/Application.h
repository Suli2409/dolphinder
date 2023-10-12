#ifndef APPLICATION_H
#define APPLICATION_H
#include <SFML/Graphics.hpp>
#include <string>
#include "Player.h"
#include "SplashScreen.h"
#include "StateManager.h"

class Application
{
public:
    Application();
    
    /// @brief Start the loop, and initialise the main sf::RenderWindow
    void loop();
private:
    void update(sf::Time dt);
    void render();
    void handleInputs(sf::Keyboard::Key key, bool state);
    void handleEvents();
    void toggleFullscreen();
    void processState();

    sf::RenderWindow window;
    StateManager* sm = StateManager::get();
    bool isFullscreen = false;
    const sf::Time frameTime = sf::seconds(1.0f / 60.0f);

    sf::Vector2u currWindowSize;

};

#endif

/// @class Application
/// @brief Manages the User interactions with the window, and regularly processes the current State via a StateManager in a main loop. 