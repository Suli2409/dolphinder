#ifndef GAMESTATE_H
#define GAMESTATE_H
#include <SFML/Graphics.hpp>

class GameState
{
public:
    virtual bool start() = 0;
    virtual bool exit() = 0;
    virtual void handleEvents(sf::Event& e) = 0;
    virtual void update() = 0;
    virtual void render() = 0;
    virtual ~GameState(){};
};
#endif
