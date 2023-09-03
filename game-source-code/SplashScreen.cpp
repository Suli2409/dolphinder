#include "SplashScreen.h"

bool SplashScreen::start()
{
    splashTexture.loadFromFile("resources/SplashScreen.png");
    splashSprite.setTexture(splashTexture);
    return true;
}

void SplashScreen::handleEvents(sf::Event& event)
{
    switch (event.type)
        {
        default:
            break;
        }
}

void SplashScreen::handleInputs(sf::Keyboard::Key key, bool state)
{
    switch (key)
        {
        default:
        if (!state){sm->setNextState(MainMenu::get());}
            break;
        }
}

void SplashScreen::render(sf::RenderWindow& window)
{
    window.draw(splashSprite);
}

SplashScreen SplashScreen::splashScreen;
SplashScreen::SplashScreen(){}