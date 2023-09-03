#ifndef SPLASHSCREEN_H
#define SPLASHSCREEN_H
#include <SFML/Graphics.hpp>
#include <string>
#include "StateManager.h"
#include "GameState.h"
#include "MainMenu.h"

class SplashScreen : public GameState

{
public:
    static SplashScreen *get(){return &splashScreen;}
    bool exit(){return true;}
    virtual bool start() override;
    virtual void update() override{};
    virtual void handleEvents(sf::Event& event) override;
    virtual void handleInputs(sf::Keyboard::Key key, bool state) override;
    virtual void render(sf::RenderWindow& window) override;
private:
    SplashScreen();
    static SplashScreen splashScreen;
    sf::Texture splashTexture;
    sf::Sprite splashSprite;
    StateManager* sm = StateManager::get();
};
#endif