#include "SplashScreen.h"

bool SplashScreen::start()
{
    titleFont.loadFromFile("resources/RobotInvaders.ttf");
    textMap["title"] = AniText("DOLPHIN-DER",titleFont,180,sf::Vector2i(800,120),sf::Color::White);
    textMap["title"].setOutlineThickness(8.f);
    textMap["title"].setOutlineColor(sf::Color(86,176,255));
    textMap["instruction"] = AniText("PRESS ANY BUTTON",titleFont,60,sf::Vector2i(800,750));
    textMap["Use the"] = AniText("Use the",titleFont,40,sf::Vector2i(350,350));
    textMap["keys to move"] = AniText("keys to move",titleFont,40,sf::Vector2i(350,600));
    textMap["esc - exit"] = AniText("ESC - Exit",titleFont,20,sf::Vector2i(50,800), sf::Color(100,100,100), AniText::Align::Left);
    textMap["f11 - togglefullscreen"] = AniText("F11 - Toggle Fullscreen",titleFont,20,sf::Vector2i(50,850), sf::Color(100,100,100) , AniText::Align::Left);

    textures["wasd"].loadFromFile("resources/WASD.png");
    sprites["wasd"] = AniSprite(textures["wasd"],sf::Vector2f(1,1),sf::Vector2f(350,500),sf::Color::White);
    textures["dolphin"].loadFromFile("resources/DolphinIdle.png");
    sprites["dolphin"] = AniSprite(textures["dolphin"],sf::Vector2f(12,12),sf::Vector2f(900,500),sf::Color::White);
    textures["gun"].loadFromFile("resources/Gun.png");
    sprites["gun"] = AniSprite(textures["gun"],sf::Vector2f(12,12),sf::Vector2f(900,500),sf::Color::White);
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
    textMap["title"].wiggle(1.f,2.f,dt);
    textMap["Use the"].wiggle(1.f,2.f,dt);
    textMap["keys to move"].wiggle(1.f,2.f,dt);
    sprites["wasd"].wiggle(1.f,2.f,dt);
    sprites["dolphin"].wiggle(1.f,2.f,dt);
    textMap["instruction"].colourLerp(sf::Color::Black,sf::Color(86,176,255),5.f,dt);
    textMap["Use the"].colourLerp(sf::Color::Red,sf::Color::Blue,5.f,dt);
    textMap["keys to move"].colourLerp(sf::Color::Red,sf::Color::Blue,5.f,dt);
    sprites["wasd"].colourLerp(sf::Color::Red,sf::Color::Blue,5.f,dt);
}

template <typename T>
void SplashScreen::drawObjects(sf::RenderWindow& window, std::map<std::string, T>& map)
{
    for (auto iter : map)
        window.draw(iter.second);
    
}