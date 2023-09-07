#include "MainMenu.h"

bool MainMenu::start()
{
    titleFont.loadFromFile("resources/RobotInvaders.ttf");
    textMap["title"] = AniText("DOLPHIN-DER",titleFont,180,sf::Vector2i(800,120),sf::Color::White);
    textMap["title"].setOutlineThickness(8.f);
    textMap["title"].setOutlineColor(sf::Color(86,176,255));
    textMap["Use the"] = AniText("Use the",titleFont,40,sf::Vector2i(350,350));
    textMap["keys to move"] = AniText("keys to move",titleFont,40,sf::Vector2i(350,600));
    textMap["Press"] = AniText("Press the",titleFont,40,sf::Vector2i(1250,350));
    textMap["enterkey"] = AniText("ENTER",titleFont,60,sf::Vector2i(1250,475));
    textMap["key to proceed"] = AniText("key to proceed",titleFont,40,sf::Vector2i(1250,600));
    textMap["START"] = AniText("START",titleFont,60,sf::Vector2i(800,450));
    textMap["SCORES"] = AniText("SCORES (WIP)",titleFont,60,sf::Vector2i(800,550), sf::Color(100,100,100));
    textMap["EXIT"] = AniText("EXIT",titleFont,60,sf::Vector2i(800,650));
    textures["wasd"].loadFromFile("resources/WASD.png");
    sprites["wasd"] = AniSprite(textures["wasd"],sf::Vector2f(1,1),sf::Vector2f(350,500),sf::Color::White);

    menuItems.push_back(&textMap["START"]);
    //menuItems.push_back(&textMap["SCORES"]); //WIP
    menuItems.push_back(&textMap["EXIT"]);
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
    case (sf::Keyboard::S):
        if(currentMenuItem < menuItems.size()-1  && !state) {currentMenuItem++;}
        break;
    case (sf::Keyboard::W):
        if(currentMenuItem > 0 && !state) {currentMenuItem--;}
        break;
    case (sf::Keyboard::Enter):
        if (!state && currentMenuItem == 0){sm->setNextState(new GamePlay());}
        if (!state && currentMenuItem == menuItems.size()-1){sm->setNextState(new SplashScreen());}
        break;
    default:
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
    for(auto iter : menuItems)
        (*iter).setFillColor(sf::Color::White);
    menuItems[currentMenuItem]->setFillColor(sf::Color(86,176,255));
    textMap["title"].wiggle(1.f,2.f,dt);
    auto fadeOut = 0.5f;
    textMap["Use the"].colourLerp(sf::Color::Black,sf::Color::Black,fadeOut,dt);
    textMap["keys to move"].colourLerp(sf::Color::Black,sf::Color::Black,fadeOut,dt);
    textMap["Press"].colourLerp(sf::Color::Black,sf::Color::Black,fadeOut,dt);
    textMap["enterkey"].colourLerp(sf::Color::Black,sf::Color::Black,fadeOut,dt);
    textMap["key to proceed"].colourLerp(sf::Color::Black,sf::Color::Black,fadeOut,dt);
    sprites["wasd"].colourLerp(sf::Color::Black,sf::Color::Black,fadeOut,dt);
}

template <typename T>
void MainMenu::drawObjects(sf::RenderWindow& window, std::map<std::string, T>& map)
{
    for (auto iter : map)
        window.draw(iter.second);
    
}
