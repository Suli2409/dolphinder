#include "SplashScreen.h"

bool SplashScreen::start()
{
    //TODO: Make coordinates relative to view, instead of absolute
    titleFont.loadFromFile("resources/RobotInvaders.ttf");
    textMap["title"] = AniText("DOLPHIN-DER",titleFont,180,sf::Vector2i(800,200),sf::Color::White);
    textMap["title"].setOutlineThickness(8.f);
    textMap["title"].setOutlineColor(sf::Color(8, 140, 255));
    textMap["instruction"] = AniText("PRESS ANY BUTTON",titleFont,60,sf::Vector2i(800,750), sf::Color(86,176,255));
    textMap["Use the"] = AniText("Use the",titleFont,40,sf::Vector2i(350,400));
    textMap["keys to move"] = AniText("keys to move",titleFont,40,sf::Vector2i(350,650));
    textMap["Use the arrow"] = AniText("Use the arrow",titleFont,40,sf::Vector2i(1250,450));
    textMap["keys to aim"] = AniText("keys to aim",titleFont,40,sf::Vector2i(1250,625));
    textMap["esc - exit"] = AniText("ESC - Exit",titleFont,20,sf::Vector2i(50,800), sf::Color(100,100,100), AniText::Align::Left);
    textMap["f11 - togglefullscreen"] = AniText("F11 - Toggle Fullscreen",titleFont,20,sf::Vector2i(50,850), sf::Color(100,100,100) , AniText::Align::Left);

    textures["wasd"].loadFromFile("resources/WASD.png");
    sprites["wasd"] = AniSprite(textures["wasd"],sf::Vector2f(1,1),sf::Vector2f(350,550),sf::Color::White);
    textures["arrowKeys"].loadFromFile("resources/ArrowKeys.png");
    sprites["arrowKeys"] = AniSprite(textures["arrowKeys"],sf::Vector2f(1,1),sf::Vector2f(1250,550),sf::Color::White);
    textures["dolphin"].loadFromFile("resources/DolphinIdle.png");
    sprites["dolphin"] = AniSprite(textures["dolphin"],sf::Vector2f(11,11),sf::Vector2f(725,100),sf::Color::White);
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

void SplashScreen::render()
{
    sm->context.window->setView(baseView);
    drawObjects(sprites);
    drawObjects(textMap);
}

void SplashScreen::update(sf::Time dt)
{
    textMap["title"].wiggle(1.f,2.f,dt);
    textMap["Use the"].wiggle(1.f,2.f,dt);
    textMap["keys to move"].wiggle(1.f,2.f,dt);
    textMap["Use the arrow"].wiggle(1.f,2.f,dt);
    textMap["keys to aim"].wiggle(1.f,2.f,dt);
    sprites["arrowKeys"].wiggle(1.f,2.f,dt);
    sprites["wasd"].wiggle(1.f,2.f,dt);
    sprites["dolphin"].wiggle(1.f,2.f,dt);
    textMap["instruction"].colourLerp(sf::Color::Black,sf::Color(86,176,255),5.f,dt);
    textMap["Use the"].colourLerp(sf::Color::Red,sf::Color::Blue,5.f,dt);
    textMap["keys to move"].colourLerp(sf::Color::Red,sf::Color::Blue,5.f,dt);
    sprites["wasd"].colourLerp(sf::Color::Red,sf::Color::Blue,5.f,dt);
    textMap["Use the arrow"].colourLerp(sf::Color::Red,sf::Color::Blue,5.f,dt);
    textMap["keys to aim"].colourLerp(sf::Color::Red,sf::Color::Blue,5.f,dt);
    sprites["arrowKeys"].colourLerp(sf::Color::Red,sf::Color::Blue,5.f,dt);
}

template <typename T>
void SplashScreen::drawObjects(std::map<std::string, T>& map)
{
    for (auto iter : map)
        sm->context.window->draw(iter.second);
    
}