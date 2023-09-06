#include "SplashScreen.h"

bool SplashScreen::start()
{
    titleFont.loadFromFile("resources/RobotInvaders.ttf");
    textures["wasd"].loadFromFile("resources/wasd.png");
    textMap["title"] = AniText(sf::String("DOLPHIN-DER"),titleFont,180,sf::Vector2i(800,120));
    textMap["instruction"] = AniText(sf::String("PRESS ANY BUTTON"),titleFont,60,sf::Vector2i(800,750));
    textMap["Use the"] = AniText(sf::String("Use the"),titleFont,40,sf::Vector2i(350,350));
    textMap["keys to move"] = AniText(sf::String("keys to move"),titleFont,40,sf::Vector2i(350,600));
    sprites["wasd"].setTexture(textures["wasd"]);

    sprites["wasd"].setOrigin(textures["wasd"].getSize().x/2,textures["wasd"].getSize().y/2);
    sprites["wasd"].setPosition(350,500);
    sprites["wasd"].setColor(sf::Color::White);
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
    drawObjects(window,textMap);
    drawObjects(window,sprites);
}

void SplashScreen::update(sf::Time dt)
{
    textMap["title"].wiggleText(1.f,2.f,dt);
    textMap["Use the"].wiggleText(1.f,2.f,dt);
    textMap["keys to move"].wiggleText(1.f,2.f,dt);
}

template <typename T>
void SplashScreen::drawObjects(sf::RenderWindow& window, std::map<std::string, T>& map)
{
    for (auto iter = map.begin(); iter != map.end(); iter++)
    {
        window.draw(iter->second);
    }
    
}