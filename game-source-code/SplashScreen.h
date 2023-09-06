#ifndef SPLASHSCREEN_H
#define SPLASHSCREEN_H
#include <SFML/Graphics.hpp>
#include <string>
#include "StateManager.h"
#include "AniText.h"
#include "GameState.h"
#include "MainMenu.h"

class SplashScreen : public GameState

{
public:
    SplashScreen(){};
    bool exit(){return true;}
    virtual bool start() override;
    virtual void update(sf::Time dt) override;
    virtual void handleEvents(sf::Event& event) override;
    virtual void handleInputs(sf::Keyboard::Key key, bool state) override;
    virtual void render(sf::RenderWindow& window) override;
private:
    sf::Font titleFont;
    AniText titleText = AniText();
    StateManager* sm = StateManager::get();
};
#endif