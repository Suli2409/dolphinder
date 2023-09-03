#ifndef GAMESTATE_H
#define GAMESTATE_H
#include <SFML/Graphics.hpp>
#include "StateManager.h"

class GameState
{
public:
    virtual bool start() = 0;
    virtual bool exit() = 0;
    virtual void handleEvents(sf::Event& event) = 0;
    virtual void handleInputs(sf::Keyboard::Key key, bool state) = 0;
    virtual void update(sf::Time dt) = 0;
    virtual void render(sf::RenderWindow& window) = 0;
    virtual ~GameState(){};
};
#endif
