#include "Game.h"

Game::Game() : window(sf::VideoMode(1600, 900), "Defender", sf::Style::Titlebar | sf::Style::Close)
{
    window.setFramerateLimit(60);
}
void Game::loop()
{
    while (window.isOpen())
    {
        handleInputs();
        render();
    }
}

void Game::render()
{
    window.clear();
    if (gameState == GameState::SplashScreen)
    {
        window.draw(*splashScreen.getScreen());
    }
    window.display();
}

void Game::handleInputs()
{
    sf::Event event;
    while (window.pollEvent(event))
    {
        switch (event.type)
        {
        case sf::Event::KeyReleased:
            if (event.key.code == sf::Keyboard::Escape) { window.close(); break;}
            if (event.key.code == sf::Keyboard::F11)
            {
                window.create(sf::VideoMode(1600, 900), isFullscreen ? "Defender" : "DefenderFS", isFullscreen ? (sf::Style::Titlebar | sf::Style::Close) : sf::Style::Fullscreen);
                isFullscreen = !isFullscreen;
                break;
            }
            if (gameState == GameState::SplashScreen) { gameState = GameState::Running; }
            break;

        case sf::Event::Closed:
            window.close();
            break;

        default:
            break;
        }
    }
}