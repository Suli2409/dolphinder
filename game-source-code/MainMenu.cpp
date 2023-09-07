#include "MainMenu.h"

bool MainMenu::start()
{
    titleFont.loadFromFile("resources/RobotInvaders.ttf");
    textMap["title"] = AniText("DOLPHIN-DER",titleFont,180,sf::Vector2i(800,120),sf::Color::White);
    textMap["title"].setOutlineThickness(8.f);
    textMap["title"].setOutlineColor(sf::Color(86,176,255));
    textMap["Use the"] = AniText("Use the",titleFont,40,sf::Vector2i(350,350));
    textMap["keys to move"] = AniText("keys to move",titleFont,40,sf::Vector2i(350,600));
    textMap["START"] = AniText("START",titleFont,60,sf::Vector2i(800,450));

    textures["wasd"].loadFromFile("resources/WASD.png");
    sprites["wasd"] = AniSprite(textures["wasd"],sf::Vector2f(1,1),sf::Vector2f(350,500),sf::Color::White);
    return true;
}

void MainMenu::handleEvents(sf::Event &event)
{
    switch (event.type)
    {
    default:
        break;
    }
}

void MainMenu::handleInputs(sf::Keyboard::Key key, bool state)
{
    switch (key)
    {
    case (sf::Keyboard::Enter):
        break;
    default:
        if (!state){sm->setNextState(new GamePlay());}
        break;
    }
}

void MainMenu::render(sf::RenderWindow &window)
{
    drawObjects(window,textMap);
    drawObjects(window,sprites);
}

void MainMenu::update(sf::Time dt)
{
    textMap["title"].wiggle(1.f,2.f,dt);
    textMap["Use the"].colourLerp(sf::Color::Black,sf::Color::Black,1.f,dt);
    textMap["keys to move"].colourLerp(sf::Color::Black,sf::Color::Black,1.f,dt);
    sprites["wasd"].colourLerp(sf::Color::Black,sf::Color::Black,1.f,dt);
}

template <typename T>
void MainMenu::drawObjects(sf::RenderWindow& window, std::map<std::string, T>& map)
{
    for (auto iter : map)
        window.draw(iter.second);
    
}
