#include "Game.h"
#define PLAYER_SPEED 10.f

Game::Game() : window(sf::VideoMode(1600, 900), "Defender", sf::Style::Titlebar | sf::Style::Close), player(PLAYER_SPEED)
{
    window.setFramerateLimit(60);
}
void Game::loop()
{
    while (window.isOpen())
    {
        update();
        handleEvents();
        render();
    }
}

void Game::update()
{
    player.update();
}

void Game::render()
{
    window.clear();
    if (gameState == GameState::SplashScreen)
    {
        window.draw(*splashScreen.getScreen());
    }

    if(gameState == GameState::Running){
        player.drawPlayer(window);
    }

    window.display();
}

void Game::handleEvents()
{
    sf::Event event;
    while (window.pollEvent(event))
    {
        switch (event.type)
        {

        case sf::Event::KeyPressed:
            handleInputs(event.key.code, true);
            break;

        case sf::Event::KeyReleased:
            handleInputs(event.key.code, false);
            break;

        case sf::Event::Closed:
            window.close();
            break;

        default:
            break;
        }
    }
}

void Game::handleInputs(sf::Keyboard::Key key, bool state)
{
    switch (key)
    {
    case sf::Keyboard::F11:
        if (!state){toggleFullscreen();}
        break;

    case sf::Keyboard::Escape:
        if (!state){window.close();}
        break;
        
    default:
        if (!state && gameState == GameState::SplashScreen){gameState = GameState::Running;}
        player.handleDirectionalInput(key,state);
        break;
    }
}

void Game::toggleFullscreen()
{
    window.create(sf::VideoMode(1600, 900), isFullscreen ? "Defender" : "DefenderFS", isFullscreen ? (sf::Style::Titlebar | sf::Style::Close) : sf::Style::Fullscreen);
    isFullscreen = !isFullscreen;
}