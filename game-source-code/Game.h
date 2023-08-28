#ifndef GAME_H
#define GAME_H
#include <SFML/Graphics.hpp>
#include <string>

enum class GameState { Running, SplashScreen };

class Game
{
public:
    Game();
    void loop();
private:
    void render();

    GameState gameState = GameState::SplashScreen;
    sf::Texture splashTexture;
    sf::Sprite splashScreen;
    sf::RenderWindow window;
};

#endif