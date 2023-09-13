#include "GamePlay.h"
#define WINDOW_SIZE_X 1600
#define WINDOW_SIZE_Y 900
#define PLAYER_SPEED 100.f
#define PLAYER_DAMPING 0.9f
#define VERTICAL_SPEED 0.5f
#define PLAYER_SIZE 2.f

GamePlay::GamePlay() : player(Player(PLAYER_SPEED, PLAYER_DAMPING, PLAYER_SIZE, VERTICAL_SPEED, sf::Vector2f(WINDOW_SIZE_X,WINDOW_SIZE_Y)))
{
    
}

bool GamePlay::start()
{
    view.setViewport(sf::FloatRect(0.f, 0.2f, 1.f, 0.8f));
    player.setView(view);
    eh.setView(view);
    for (auto i = 0; i < 10; i++)
    {
    eh.addEntity(std::make_unique<Enemy>(Enemy()));
    }
    return true;
}

void GamePlay::handleEvents(sf::Event& event)
{
    switch (event.type)
        {
        default:
            break;
        }
}

void GamePlay::handleInputs(sf::Keyboard::Key key, bool state)
{
    switch (key)
        {
        default:
            player.handleDirectionalInput(key,state);
            break;
        }
}

void GamePlay::render()
{
    sm->context.window->setView(view);
    player.drawPlayer(*(sm->context.window));
    sm->context.window->draw(eh);
}

void GamePlay::update(sf::Time dt)
{
    player.update(dt);
    eh.update(dt);
}