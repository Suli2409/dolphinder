#include "MainMenu.h"

bool MainMenu::start()
{
    titleFont.loadFromFile("resources/RobotInvaders.ttf");
    textMap["title"] = AniText("DOLPHIN-DER",titleFont,180,sf::Vector2i(800,120),sf::Color::White);
    textMap["title"].setOutlineThickness(8.f);
    textMap["title"].setOutlineColor(sf::Color(86,176,255));
    textMap["Use the"] = AniText("Use",titleFont,60,sf::Vector2i(500,380), sf::Color(86,176,255));
    textMap["keys to select"] = AniText("to make a selection",titleFont,50,sf::Vector2i(500,630), sf::Color(86,176,255));
    textMap["winCondition"] = AniText("Defeat 50 Enemies to Win!",titleFont,30,sf::Vector2i(800,850), sf::Color::Green);
    textMap["Press"] = AniText("Press the \"ENTER\" key to proceed",titleFont,50,sf::Vector2i(800,800));
    textMap["Press"].setOutlineThickness(4.f);
    textMap["Press"].setOutlineColor(sf::Color(8, 140, 255));
    textMap["START"] = AniText("START",titleFont,60,sf::Vector2i(1300,400), sf::Color::White, AniText::Align::Right);
    textMap["SCORES"] = AniText("SCORES",titleFont,60,sf::Vector2i(1300,500), sf::Color::White, AniText::Align::Right);
    textMap["BACK"] = AniText("BACK",titleFont,60,sf::Vector2i(1300,600), sf::Color::White, AniText::Align::Right);
    textures["wasd"].loadFromFile("resources/WASD.png");
    sprites["wasd"] = AniSprite(textures["wasd"],sf::Vector2f(1,1),sf::Vector2f(500,textMap["Use the"].getPosition().y+(textMap["keys to select"].getPosition().y-textMap["Use the"].getPosition().y)/2),sf::Color(86,176,255));

    menuItems.push_back(&textMap["START"]);
    menuItems.push_back(&textMap["SCORES"]);
    menuItems.push_back(&textMap["BACK"]);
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
        if (!state && currentMenuItem == 0){sm->setNextState(std::make_shared<GamePlay>());}
        if (!state && currentMenuItem == 1){sm->setNextState(std::make_shared<ScoreScreen>());}
        if (!state && currentMenuItem == menuItems.size()-1){sm->setNextState(std::make_shared<SplashScreen>());}
        break;
    default:
        break;
    }
}

void MainMenu::render()
{
    sm->context.window->setView(baseView);
    drawObjects(textMap);
    drawObjects(sprites);
}

void MainMenu::update(sf::Time dt)
{
    for(auto iter : menuItems){
        (*iter).setFillColor(sf::Color::White);
        (*iter).setOutlineThickness(0.f);
    }
    menuItems[currentMenuItem]->setFillColor(sf::Color(86,176,255));
    menuItems[currentMenuItem]->setOutlineThickness(4.f);
    menuItems[currentMenuItem]->setOutlineColor(sf::Color::White);
    textMap["title"].wiggle(1.f,2.f,dt);
    textMap["Use the"].wiggle(1.f,2.f,dt);
    textMap["keys to select"].wiggle(1.f,2.f,dt);
    sprites["wasd"].wiggle(1.f,2.f,dt);

    auto fadeOut = 0.5f;
    textMap["Use the"].colourLerp(sf::Color::Black,sf::Color(86,176,255),fadeOut,dt);
    textMap["keys to select"].colourLerp(sf::Color::Black,sf::Color(86,176,255),fadeOut,dt);
    textMap["Press"].colourLerp(sf::Color::Black,sf::Color::White,5.f,dt);
    textMap["winCondition"].colourLerp(sf::Color::Black,sf::Color::Green,5.f,dt);
    sprites["wasd"].colourLerp(sf::Color::Black,sf::Color(86,176,255),fadeOut,dt);
}

template <typename T>
void MainMenu::drawObjects(std::map<std::string, T>& map)
{
    for (auto iter : map)
        sm->context.window->draw(iter.second);
    
}
