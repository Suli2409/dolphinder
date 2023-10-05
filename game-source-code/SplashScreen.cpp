#include "SplashScreen.h"

bool SplashScreen::start()
{
    auto aimInstPos = 600;
    auto moveInstPos = 250;
    auto shootInstPos = 950;
    auto shieldInstPos = 1330;
    auto topInstruction = 450;
    auto bottomInstruction = 625;
    auto pictureInstruction = 537;

    titleFont.loadFromFile("resources/RobotInvaders.ttf");
    textMap["title"] = std::make_shared<AniText>("DOLPHIN-DER",titleFont,180,sf::Vector2i(horizontalScreenSize/2,250),sf::Color::White);
    textMap["title"]->setOutlineThickness(8.f);
    textMap["title"]->setOutlineColor(sf::Color(8, 140, 255));
    textMap["proceedInstruction1"] = std::make_shared<AniText>("PRESS ANY BUTTON",titleFont,60,sf::Vector2i(horizontalScreenSize/2,750), sf::Color(86,176,255));
    textMap["proceedInstruction1"]->setOutlineThickness(8.f);
    textMap["proceedInstruction1"]->setOutlineColor(sf::Color(8, 140, 255));
    textMap["moveInstruction1"] = std::make_shared<AniText>("Use the",titleFont,40,sf::Vector2i(moveInstPos,topInstruction));
    textMap["moveInstruction2"] = std::make_shared<AniText>("keys to move",titleFont,40,sf::Vector2i(moveInstPos,bottomInstruction));
    textMap["aimInstruction1"] = std::make_shared<AniText>("Use the arrow",titleFont,40,sf::Vector2i(aimInstPos,topInstruction));
    textMap["aimInstruction2"] = std::make_shared<AniText>("keys to aim",titleFont,40,sf::Vector2i(aimInstPos,bottomInstruction));
    textMap["shootInstruction1"] = std::make_shared<AniText>("Use",titleFont,40,sf::Vector2i(shootInstPos,topInstruction));
    textMap["shootInstruction2"] = std::make_shared<AniText>("to fire a laser",titleFont,40,sf::Vector2i(shootInstPos,bottomInstruction));
    textMap["shieldInstruction1"] = std::make_shared<AniText>("Use",titleFont,40,sf::Vector2i(shieldInstPos,topInstruction));
    textMap["shieldInstruction2"] = std::make_shared<AniText>("to shield up",titleFont,40,sf::Vector2i(shieldInstPos,bottomInstruction));
    textMap["esc - exit"] = std::make_shared<AniText>("ESC - Exit",titleFont,20,sf::Vector2i(50,800), sf::Color(100,100,100), AniText::Align::Left);
    textMap["f11 - togglefullscreen"] = std::make_shared<AniText>("F11 - Toggle Fullscreen",titleFont,20,sf::Vector2i(50,850), sf::Color(100,100,100) , AniText::Align::Left);

    textures["wasd"].loadFromFile("resources/WASD.png");
    textures["arrowKeys"].loadFromFile("resources/ArrowKeys.png");
    textures["dolphin"].loadFromFile("resources/DolphinIdle.png");
    textures["spaceKey"].loadFromFile("resources/SpaceKey.png");
    textures["lshiftKey"].loadFromFile("resources/LShiftKey.png");

    sprites["wasd"] = std::make_shared<AniSprite>(textures["wasd"],sf::Vector2f(0.75f,0.75f),sf::Vector2f(moveInstPos,pictureInstruction),sf::Color::White);
    sprites["arrowKeys"] = std::make_shared<AniSprite>(textures["arrowKeys"],sf::Vector2f(1,1),sf::Vector2f(aimInstPos,pictureInstruction),sf::Color::White);
    sprites["spaceKey"] = std::make_shared<AniSprite>(textures["spaceKey"],sf::Vector2f(1,1),sf::Vector2f(shootInstPos,pictureInstruction),sf::Color::White);
    sprites["lshiftKey"] = std::make_shared<AniSprite>(textures["lshiftKey"],sf::Vector2f(1,1),sf::Vector2f(shieldInstPos,pictureInstruction),sf::Color::White);
    sprites["dolphin"] = std::make_shared<AniSprite>(textures["dolphin"],sf::Vector2f(11,11),sf::Vector2f(horizontalScreenSize/2 - 75,100),sf::Color::White);

    addToAnimGroup(_toWiggle,sprites["wasd"]);
    addToAnimGroup(_toWiggle,sprites["arrowKeys"]);
    addToAnimGroup(_toWiggle,sprites["spaceKey"]);
    addToAnimGroup(_toWiggle,sprites["lshiftKey"]);
    addToAnimGroup(_toWiggle,sprites["dolphin"]);
    addToAnimGroup(_toWiggle,textMap["title"]);
    addToAnimGroup(_toWiggle,textMap["proceedInstruction1"]);
    addToAnimGroup(_toWiggle,textMap["moveInstruction1"]);
    addToAnimGroup(_toWiggle,textMap["moveInstruction2"]);
    addToAnimGroup(_toWiggle,textMap["aimInstruction1"]);
    addToAnimGroup(_toWiggle,textMap["aimInstruction2"]);
    addToAnimGroup(_toWiggle,textMap["shootInstruction1"]);
    addToAnimGroup(_toWiggle,textMap["shootInstruction2"]);
    addToAnimGroup(_toWiggle,textMap["shieldInstruction1"]);
    addToAnimGroup(_toWiggle,textMap["shieldInstruction2"]);

    addToAnimGroup(_toLerpBlueRed,sprites["wasd"]);
    addToAnimGroup(_toLerpBlueRed,sprites["arrowKeys"]);
    addToAnimGroup(_toLerpBlueRed,sprites["spaceKey"]);
    addToAnimGroup(_toLerpBlueRed,sprites["lshiftKey"]);
    addToAnimGroup(_toLerpBlueRed,textMap["moveInstruction1"]);
    addToAnimGroup(_toLerpBlueRed,textMap["moveInstruction2"]);
    addToAnimGroup(_toLerpBlueRed,textMap["aimInstruction1"]);
    addToAnimGroup(_toLerpBlueRed,textMap["aimInstruction2"]);
    addToAnimGroup(_toLerpBlueRed,textMap["shootInstruction1"]);
    addToAnimGroup(_toLerpBlueRed,textMap["shootInstruction2"]);
    addToAnimGroup(_toLerpBlueRed,textMap["shieldInstruction1"]);
    addToAnimGroup(_toLerpBlueRed,textMap["shieldInstruction2"]);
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
        if (!state){sm->setNextState(std::make_shared<MainMenu>());}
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
    auto colorRate = 5.f;
    auto wiggleAmount = 1.f;
    auto wiggleRate = 2.f;
    for(auto iter : _toWiggle){ iter->wiggle(wiggleAmount,wiggleRate,dt);};
    for(auto iter : _toLerpBlueRed){ iter->colourLerp(sf::Color::Blue,sf::Color::Red,colorRate,dt);};
    textMap["proceedInstruction1"]->colourLerp(sf::Color::Black,sf::Color(86,176,255),colorRate,dt);
}

template <typename T>
void SplashScreen::drawObjects(std::map<std::string, T>& map)
{
    for (auto iter : map)
        sm->context.window->draw(*(iter.second));
    
}

void SplashScreen::addToAnimGroup(animationGroup& group, animatablePtr target)
{
    group.push_back(target);
}