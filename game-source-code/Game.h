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
    void update();
    void render();
    void handleInputs(sf::Keyboard::Key key, bool state);
    void handleEvents();
    void toggleFullscreen();
    void processState();

    Player player;

    sf::RenderWindow window;
    StateManager* sm = StateManager::get();
    bool isFullscreen = false;

};

#endif