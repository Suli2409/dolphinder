#ifndef MAINMENU_H
#define MAINMENU_H
#include <SFML/Graphics.hpp>
#include <string>
#include "StateManager.h"
#include "GameState.h"
#include "GamePlay.h"

class MainMenu : public GameState
{
public:
    MainMenu(){};
    bool exit() { return true; }
    virtual bool start() override;
    virtual void update(sf::Time dt = sf::seconds(1.0f)) override{};
    virtual void handleEvents(sf::Event &event) override;
    virtual void handleInputs(sf::Keyboard::Key key, bool state) override;
    virtual void render(sf::RenderWindow &window) override;

private:
    sf::Texture splashTexture;
    sf::Sprite splashSprite;
    StateManager *sm = StateManager::get();
};
#endif