#ifndef GAME_H
#define GAME_H
#include <SFML/Graphics.hpp>
#include <string>
#include "SplashScreen.h"

enum class GameState { Running, SplashScreen };

class Game
{
public:
    Game();
    void loop();
private:
    void render();
    void handleInputs();

    GameState gameState = GameState::SplashScreen;
    SplashScreen splashScreen;
    sf::RenderWindow window;
    bool isFullscreen = false;

};

#endif