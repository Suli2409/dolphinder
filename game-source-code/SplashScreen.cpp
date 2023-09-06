#include "SplashScreen.h"

bool SplashScreen::start()
{
    titleFont.loadFromFile("resources/RobotInvaders.ttf");
    titleText = AniText(sf::String("DOLPHIN-DER"),titleFont,180,sf::Vector2i(800,150));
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
        if (!state){sm->setNextState(new MainMenu);}
            break;
        }
}

void SplashScreen::render(sf::RenderWindow& window)
{
    window.draw(titleText);
}

void SplashScreen::update(sf::Time dt)
{
    titleText.wiggleText(1.f,2.f,dt);
}