#ifndef GAME_H
#define GAME_H
#include <SFML/Graphics.hpp>
#include <string>
#include "Player.h"
#include "SplashScreen.h"

enum class GameState { Running, SplashScreen };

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

    Player player;

    GameState gameState = GameState::SplashScreen;
    SplashScreen splashScreen;
    sf::RenderWindow window;
    bool isFullscreen = false;

};

#endif