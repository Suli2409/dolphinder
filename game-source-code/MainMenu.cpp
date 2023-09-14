#include "MainMenu.h"

bool MainMenu::start()
{
    //TODO: Make coordinates relative to view, instead of absolute
    titleFont.loadFromFile("resources/RobotInvaders.ttf");
    textMap["title"] = AniText("DOLPHIN-DER",titleFont,180,sf::Vector2i(800,120),sf::Color::White);
    textMap["title"].setOutlineThickness(8.f);
    textMap["title"].setOutlineColor(sf::Color(86,176,255));
    textMap["Use the"] = AniText("Use",titleFont,60,sf::Vector2i(500,380), sf::Color(86,176,255));
    textMap["keys to select"] = AniText("to make a selection",titleFont,50,sf::Vector2i(500,630), sf::Color(86,176,255));
    textMap["Press"] = AniText("Press the \"ENTER\" key to proceed",titleFont,50,sf::Vector2i(800,800));
    //textMap["enterkey"] = AniText("ENTER",titleFont,60,sf::Vector2i(1250,475));
    //textMap["key to proceed"] = AniText("key to proceed",titleFont,40,sf::Vector2i(1250,600));
    textMap["START"] = AniText("START",titleFont,60,sf::Vector2i(1300,400), sf::Color::White, AniText::Align::Right);
    textMap["SCORES"] = AniText("SCORES (WIP)",titleFont,60,sf::Vector2i(1300,500), sf::Color(100,100,100), AniText::Align::Right);
    textMap["EXIT"] = AniText("EXIT",titleFont,60,sf::Vector2i(1300,600), sf::Color::White, AniText::Align::Right);
    textures["wasd"].loadFromFile("resources/WASD.png");
    sprites["wasd"] = AniSprite(textures["wasd"],sf::Vector2f(1,1),sf::Vector2f(500,530),sf::Color(86,176,255));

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
    case (sf::Keyboard::D):
        if(currentMenuItem < menuItems.size()-1  && !state) {currentMenuItem++;}
        break;
    case (sf::Keyboard::A):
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

void MainMenu::render()
{
    drawObjects(textMap);
    drawObjects(sprites);
}

void MainMenu::update(sf::Time dt)
{
    for(auto iter : menuItems)
        (*iter).setFillColor(sf::Color::White);
    menuItems[currentMenuItem]->setFillColor(sf::Color(86,176,255));
    textMap["title"].wiggle(1.f,2.f,dt);
    textMap["Use the"].wiggle(1.f,2.f,dt);
    textMap["keys to select"].wiggle(1.f,2.f,dt);
    sprites["wasd"].wiggle(1.f,2.f,dt);

    auto fadeOut = 0.5f;
    textMap["Use the"].colourLerp(sf::Color::Black,sf::Color(86,176,255),fadeOut,dt);
    textMap["keys to select"].colourLerp(sf::Color::Black,sf::Color(86,176,255),fadeOut,dt);
    textMap["Press"].colourLerp(sf::Color::Black,sf::Color::Blue,5.f,dt);
    sprites["wasd"].colourLerp(sf::Color::Black,sf::Color(86,176,255),fadeOut,dt);
}

template <typename T>
void MainMenu::drawObjects(std::map<std::string, T>& map)
{
    for (auto iter : map)
        sm->context.window->draw(iter.second);
    
}
