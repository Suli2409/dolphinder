#ifndef SPLASHSCREEN_H
#define SPLASHSCREEN_H
#include <SFML/Graphics.hpp>
#include <string>
#include "GameState.h"

class SplashScreen : public GameState
{
public:
    static SplashScreen *get(){return &splashScreen;}
    bool exit(){return true;}
    virtual bool start() override{
        splashTexture.loadFromFile("resources/SplashScreen.png");
        splashSprite.setTexture(splashTexture);
        return true;};
    virtual void update() override{};
    virtual void handleEvents(sf::Event &event) override{};
    virtual void render() override{};
    void handleInputs(sf::Keyboard::Key key, bool state){};
private:
    SplashScreen();
    static SplashScreen splashScreen;
    sf::Texture splashTexture;
    sf::Sprite splashSprite;
};
#endif