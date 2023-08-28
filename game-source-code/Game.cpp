#include "Game.h"

Game::Game() : window(sf::VideoMode(1600, 900), "Defender", sf::Style::Titlebar | sf::Style::Close){
    window.setFramerateLimit(60);
    splashTexture.loadFromFile("resources/SplashScreen.png");
    splashScreen.setTexture(splashTexture);
}
void Game::loop()
{
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            switch (event.type)
            {
            case sf::Event::KeyReleased:
                if (gameState == GameState::SplashScreen)
                {
                    gameState = GameState::Running;
                }
                if (event.key.code == sf::Keyboard::Escape) { window.close(); }
                break;
            case sf::Event::Closed:
                window.close();
                break;
            default:
                break;
            }
        }
        render();
    }
}
void Game::render()
{
    window.clear();
    if (gameState == GameState::SplashScreen) { window.draw(splashScreen); }
    window.display();
}