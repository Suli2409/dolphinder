#include "GamePlay.h"
#define WINDOW_SIZE_X 1600
#define WINDOW_SIZE_Y 900
#define PLAYER_SPEED 1000.f

bool GamePlay::start()
{
    player = Player(PLAYER_SPEED,sf::Vector2f(WINDOW_SIZE_X/2,WINDOW_SIZE_Y/2));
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

void GamePlay::render(sf::RenderWindow& window)
{
    player.drawPlayer(window);
}

void GamePlay::update(sf::Time dt)
{
    player.update(dt);
}