#include "GameOverScreen.h"

GameOverScreen::GameOverScreen(int score, bool winGame) : _score(score), _isWinner(winGame)
{

}

bool GameOverScreen::start()
{
    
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