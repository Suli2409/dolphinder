#ifndef GAMEPLAY_H
#define GAMEPLAY_H
#include <SFML/Graphics.hpp>
#include <string>
#include "Player.h"

#include "StateManager.h"
#include "GameState.h"
#include "MainMenu.h"

class GamePlay : public GameState

{
public:
    GamePlay(){};
    bool exit(){return true;}
    virtual bool start() override;
    virtual void update(sf::Time dt) override;
    virtual void handleEvents(sf::Event& event) override;
    virtual void handleInputs(sf::Keyboard::Key key, bool state) override;
    virtual void render(sf::RenderWindow& window) override;
private:
    Player player;
    StateManager* sm = StateManager::get();
};
#endif