#include "Game.h"
#define WINDOW_SIZE_X 1600
#define WINDOW_SIZE_Y 900
#define PLAYER_SPEED 10.f

Game::Game() : window(sf::VideoMode(WINDOW_SIZE_X, WINDOW_SIZE_Y), "Defender", sf::Style::Titlebar | sf::Style::Close)
{
    window.setVerticalSyncEnabled(true);
}
void Game::loop()
{
    sm->context.setWindowContext(window);
    sf::Clock clock;
    sf::Time timeSinceLastUpdate = sf::Time::Zero;
    sm->currentState = new SplashScreen();
    sm->currentState->start();
    while (window.isOpen())
    {
        timeSinceLastUpdate += clock.restart();
        while (timeSinceLastUpdate > frameTime)
        {
            timeSinceLastUpdate -= frameTime;
            handleEvents();
            update(frameTime);
            processState();
        }
        render();
    }
}

void Game::update(sf::Time dt)
{
    sm->currentState->update(dt);
}

void Game::render()
{
    window.clear();
    sm->currentState->render();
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
    sm->changeState();
}