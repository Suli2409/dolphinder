#include "SplashScreen.h"

bool SplashScreen::start()
{
    titleFont.loadFromFile("resources/RobotInvaders.ttf");
    textMap["title"] = AniText(sf::String("DOLPHIN-DER"),titleFont,180,sf::Vector2i(800,120));
    textMap["instruction"] = AniText(sf::String("PRESS ANY BUTTON"),titleFont,60,sf::Vector2i(800,750));
    textMap["Use the"] = AniText(sf::String("Use the"),titleFont,40,sf::Vector2i(350,350));
    textMap["keys to move"] = AniText(sf::String("keys to move"),titleFont,40,sf::Vector2i(350,600));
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
    textMap["title"].wiggleText(1.f,2.f,dt);
    textMap["Use the"].wiggleText(1.f,2.f,dt);
    textMap["keys to move"].wiggleText(1.f,2.f,dt);
}

void SplashScreen::drawText(sf::RenderWindow& window)
{
    for (auto iter = textMap.begin(); iter != textMap.end(); iter++)
    {
        window.draw(iter->second);
    }
    
}