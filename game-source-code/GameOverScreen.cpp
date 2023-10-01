#include "GameOverScreen.h"

GameOverScreen::GameOverScreen(int score, bool winGame) : _score(score), _isWinner(winGame)
{

}

bool GameOverScreen::start()
{
    titleFont.loadFromFile("resources/RobotInvaders.ttf");
    textMap["winText"] = std::make_shared<AniText>(_isWinner ? "You Win!" : "Game Over",titleFont,150,sf::Vector2i(horizontalScreenSize/2,200),sf::Color::White);
    textMap["scoreText"] = std::make_shared<AniText>("Score: " + std::to_string(_score),titleFont,100,sf::Vector2i(horizontalScreenSize/2,500),sf::Color::White);
    textMap["winText"]->setOutlineThickness(8.f);
    textMap["winText"]->setOutlineColor(sf::Color(8, 140, 255));

    textMap["proceedInstruction1"] = std::make_shared<AniText>("PRESS ANY BUTTON",titleFont,60,sf::Vector2i(horizontalScreenSize/2,750), sf::Color(86,176,255));


    return true;
}

void GameOverScreen::handleEvents(sf::Event& event)
{
    switch (event.type)
        {
        default:
            break;
        }
}

void GameOverScreen::handleInputs(sf::Keyboard::Key key, bool state)
{
    switch (key)
        {
        default:
        if (!state){sm->setNextState(new MainMenu);}
            break;
        }
}

void GameOverScreen::render()
{
    sm->context.window->setView(baseView);
    drawObjects(sprites);
    drawObjects(textMap);
}

void GameOverScreen::update(sf::Time dt)
{   

}

template <typename T>
void GameOverScreen::drawObjects(std::map<std::string, T>& map)
{
    for (auto iter : map)
        sm->context.window->draw(*(iter.second));
    
}

void GameOverScreen::addToAnimGroup(animationGroup& group, animatablePtr target)
{
    group.push_back(target);
}