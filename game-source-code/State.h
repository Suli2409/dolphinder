#ifndef STATE_H
#define STATE_H
#include <SFML/Graphics.hpp>
#include <memory>
#include "StateManager.h"
#include "AniSprite.h"
#include "AniText.h"

class State
{
public:
    virtual bool start() = 0;
    virtual bool exit() = 0;
    virtual void handleEvents(sf::Event& event) = 0;
    virtual void handleInputs(sf::Keyboard::Key key, bool state) = 0;
    virtual void update(sf::Time dt) = 0;
    virtual void render() = 0;
    virtual ~State(){};
};
#endif
