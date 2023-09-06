#include "SplashScreen.h"

bool SplashScreen::start()
{
    titleFont.loadFromFile("resources/RobotInvaders.ttf");
    textMap["titleText"] = AniText(sf::String("DOLPHIN-DER"),titleFont,180,sf::Vector2i(800,150));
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
    drawText(window);
}

void SplashScreen::update(sf::Time dt)
{
    textMap["titleText"].wiggleText(1.f,2.f,dt);
}

void SplashScreen::drawText(sf::RenderWindow& window)
{
    for (auto iter = textMap.begin(); iter != textMap.end(); iter++)
    {
        window.draw(iter->second);
    }
    
}