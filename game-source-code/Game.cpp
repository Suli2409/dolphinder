#include "Game.h"
#define WINDOW_SIZE_X 1600
#define WINDOW_SIZE_Y 900
#define PLAYER_SPEED 10.f

Game::Game() : window(sf::VideoMode(WINDOW_SIZE_X, WINDOW_SIZE_Y), "Defender", sf::Style::Titlebar | sf::Style::Close), player(PLAYER_SPEED,sf::Vector2f(WINDOW_SIZE_X/2,WINDOW_SIZE_Y/2))
{
    window.setFramerateLimit(60);
}
void Game::loop()
{
    sm->currentState = SplashScreen::get();
    sm->currentState->start();
    while (window.isOpen())
    {
        update();
        handleEvents();
        processState();
        render();
    }
}

void Game::update()
{
    sm->currentState->update();
    player.update();
}

void Game::render()
{
    window.clear();
    sm->currentState->render(window);
    //TODO:
    //player.drawPlayer(window);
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
            sm->currentState->handleEvents(event);
            break;

        case sf::Event::KeyReleased:
            handleInputs(event.key.code, false);
            sm->currentState->handleEvents(event);
            break;

        case sf::Event::Closed:
            window.close();
            break;

        default:
            sm->currentState->handleEvents(event);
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
        sm->currentState->handleInputs(key,state);
        player.handleDirectionalInput(key,state);
        break;
    }
}

void Game::toggleFullscreen()
{
    window.create(sf::VideoMode(1600, 900), isFullscreen ? "Defender" : "DefenderFS", isFullscreen ? (sf::Style::Titlebar | sf::Style::Close) : sf::Style::Fullscreen);
    isFullscreen = !isFullscreen;
}

void Game::processState()
{
    if( sm->nextState != NULL )
    {
        sm->currentState->exit();
        sm->nextState->start();
        sm->currentState = sm->nextState;
        sm->nextState = NULL;
    }
}