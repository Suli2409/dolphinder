#include "GameOverScreen.h"

GameOverScreen::GameOverScreen(int score, bool winGame) : _score(score), _isWinner(winGame)
{

}

bool GameOverScreen::start()
{
    titleFont.loadFromFile("resources/RobotInvaders.ttf");
    textMap["winText"] = std::make_shared<AniText>(_isWinner ? "You Win!" : "Game Over",titleFont,150,sf::Vector2i(horizontalScreenSize/2,150),sf::Color::White);
    textMap["winText"]->setOutlineThickness(8.f);
    textMap["winText"]->setOutlineColor(_borderColour);
    textMap["scoreText"] = std::make_shared<AniText>("Score: " + std::to_string(_score),titleFont,100,sf::Vector2i(horizontalScreenSize/2,350),sf::Color::White);
    textMap["inputInstruction"] = std::make_shared<AniText>("Type Your Name:",titleFont,65,sf::Vector2i(horizontalScreenSize/2,500),_borderColour);
    textMap["inputName"] = std::make_shared<AniText>("",titleFont,60,sf::Vector2i(horizontalScreenSize/2,625), sf::Color::White);
    textMap["inputName"]->setOutlineThickness(8.f);
    textMap["inputName"]->setOutlineColor(_borderColour);
    textMap["proceedInstruction1"] = std::make_shared<AniText>("PRESS ANY BUTTON",titleFont,60,sf::Vector2i(horizontalScreenSize/2,750), _borderColour);
    
    addToAnimGroup(_toWiggle,textMap["winText"]);
    return true;
}

void GameOverScreen::handleEvents(sf::Event& event)
{
    switch (event.type)
        {
        case (sf::Event::TextEntered):
            if (event.text.unicode > 31 && event.text.unicode < 128 && textMap["inputName"]->getString().getSize() < _maxNameLength){
                textMap["inputName"]->setString(textMap["inputName"]->getString() + static_cast<char>(event.text.unicode));
                textMap["inputName"]->setOrigin(textMap["inputName"]->getGlobalBounds().getSize()/2.f);
            }
            break;
        default:
            break;
        }
}

void GameOverScreen::handleInputs(sf::Keyboard::Key key, bool state)
{
    switch (key)
        {
        case sf::Keyboard::Key::BackSpace:
            {auto erasedText = textMap["inputName"]->getString();
            if(erasedText.getSize() > 0){
                erasedText.erase(erasedText.getSize()-1);
                textMap["inputName"]->setString(erasedText);
                textMap["inputName"]->setOrigin(textMap["inputName"]->getGlobalBounds().getSize()/2.f);
            }
            }
            break;
        case sf::Keyboard::Key::Enter:
            _currScore._playerName = textMap["inputName"]->getString();
            persistScore();
            if (!state){sm->setNextState(new MainMenu);}
        default:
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
    auto colorRate = 5.f;
    auto wiggleAmount = 1.f;
    auto wiggleRate = 2.f;
    for(auto iter : _toWiggle){ iter->wiggle(wiggleAmount,wiggleRate,dt);};
    textMap["inputInstruction"]->colourLerp(sf::Color::Black,_instructionColour,colorRate,dt);
    textMap["proceedInstruction1"]->colourLerp(sf::Color::Black,_instructionColour,colorRate,dt);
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

void GameOverScreen::persistScore()
{
    using namespace std;
    ifstream scoreFile("resources/high_scores.txt");
    auto line = ""s;
    _highScores.clear();
    for(auto i = 0; i < 5; i++){
        getline(scoreFile,line);
        stringstream s;
        s << line;
        auto scoreStr = ""s;
        auto name = ""s;
        getline(s,scoreStr,',');
        getline(s,name);
        auto score = stoi(scoreStr);
        _highScores.push_back(Score{name,score});
    }

    std::sort(_highScores.begin(), _highScores.end());
    std::reverse(_highScores.begin(), _highScores.end());

    auto pos = std::find_if(_highScores.begin(), _highScores.end(), [](auto score) {
    return score < _currScore;
    });

    _highScores.insert(pos, _currScore);
    _highScores.pop_back();
}