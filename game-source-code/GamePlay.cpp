#include "GamePlay.h"
#define WINDOW_SIZE_X 1600
#define WINDOW_SIZE_Y 900
#define PLAYER_SPEED 100.f
#define PLAYER_DAMPING 0.9f
#define VERTICAL_SPEED 0.5f
#define PLAYER_SIZE 2.f

GamePlay::GamePlay() : player(Player(PLAYER_SPEED, PLAYER_DAMPING, PLAYER_SIZE, VERTICAL_SPEED, sf::Vector2f(WINDOW_SIZE_X/2,WINDOW_SIZE_Y/2)))
{
    
}

bool GamePlay::start()
{
    //player = Player(PLAYER_SPEED, PLAYER_DAMPING, PLAYER_SIZE, VERTICAL_SPEED, sf::Vector2f(WINDOW_SIZE_X/2,WINDOW_SIZE_Y/2));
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