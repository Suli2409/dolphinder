#ifndef GAMEPLAY_H
#define GAMEPLAY_H
#include <SFML/Graphics.hpp>
#include <string>
#include <memory>

#include "Player.h"
#include "StateManager.h"
#include "EntityHandler.h"
#include "Entity.h"
#include "Enemy.h"
#include "GameState.h"
#include "MainMenu.h"

class GamePlay : public GameState

{
public:
    GamePlay();
    bool exit(){return true;}
    virtual bool start() override;
    virtual void update(sf::Time dt) override;
    virtual void handleEvents(sf::Event& event) override;
    virtual void handleInputs(sf::Keyboard::Key key, bool state) override;
    virtual void render() override;
private:
    Player player;
    StateManager* sm = StateManager::get();
    EntityHandler eh;
    sf::View view{sf::Vector2f(sm->context.window->getSize().x/2, sm->context.window->getSize().y/2),
    sf::Vector2f(sm->context.window->getSize().x, sm->context.window->getSize().y * 0.8f)};
};
#endif