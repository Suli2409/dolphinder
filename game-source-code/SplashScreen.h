#ifndef SPLASHSCREEN_H
#define SPLASHSCREEN_H
#include <SFML/Graphics.hpp>
#include <map>
#include "StateManager.h"
#include "AniText.h"
#include "GameState.h"
#include "MainMenu.h"

class SplashScreen : public GameState
{
    typedef std::map<std::string, AniText> TextMap;
public:
    SplashScreen(){};
    bool exit(){return true;}
    virtual bool start() override;
    virtual void update(sf::Time dt) override;
    virtual void handleEvents(sf::Event& event) override;
    virtual void handleInputs(sf::Keyboard::Key key, bool state) override;
    virtual void render(sf::RenderWindow& window) override;
private:
    void drawText(sf::RenderWindow& window);
    sf::Font titleFont;
    TextMap textMap;
    StateManager* sm = StateManager::get();
};
#endif