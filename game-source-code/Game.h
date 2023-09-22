#ifndef GAME_H
#define GAME_H
#include <SFML/Graphics.hpp>
#include <string>
#include "Player.h"
#include "SplashScreen.h"
#include "StateManager.h"

class Game
{
public:
    Game();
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