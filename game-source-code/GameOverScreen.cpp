#include "GameOverScreen.h"

GameOverScreen::GameOverScreen(int score, bool winGame) : _isWinner(winGame)
{
    _currScore._playerScore = score;
    loadPreviousScores();
}

bool GameOverScreen::start()
{
    titleFont.loadFromFile("resources/RobotInvaders.ttf");
    textMap["winText"] = std::make_shared<AniText>(_isWinner ? "You Win!" : "Game Over",titleFont,150,sf::Vector2i(horizontalScreenSize/2,150),sf::Color::White);
    textMap["winText"]->setOutlineThickness(8.f);
    textMap["winText"]->setOutlineColor(_borderColour);
    textMap["scoreText"] = std::make_shared<AniText>("Score: " + std::to_string(_currScore._playerScore),titleFont,100,sf::Vector2i(horizontalScreenSize/2,350),sf::Color::White);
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
            if(!state){
            _currScore._playerName = textMap["inputName"]->getString();
            persistScore();
            sm->setNextState(new MainMenu);}
            break;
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
    insertCurrentScore();
    saveScoreList();
}

void GameOverScreen::saveScoreList()
{
    using namespace std;
    ofstream scoreFile;
    scoreFile.open("resources/high_scores.txt", std::ofstream::out | std::ofstream::trunc);
    for(auto iter : _highScores){
        scoreFile << to_string(iter._playerScore) + "," + iter._playerName + "\n";
    }
}

bool GameOverScreen::insertCurrentScore()
{
    auto currScore = _currScore;
    auto pos = std::find_if(_highScores.begin(), _highScores.end(), [currScore](auto score) {
    return score < currScore;
    });

    _highScores.insert(pos, _currScore);
    _highScores.pop_back();
    return true;
}

void GameOverScreen::loadPreviousScores()
{
    using namespace std;
    if (ifstream scoreFile{"resources/high_scores.txt"})
    {
        try{
        auto line = ""s;
        for (auto i = 0; i < _maxSavedScores; i++)
            {
                getline(scoreFile, line);
                stringstream s;
                s << line;
                auto scoreStr = ""s;
                auto name = ""s;
                getline(s, scoreStr, ',');
                getline(s, name);
                auto score = stoi(scoreStr);
                _highScores.push_back(Score{name, score});
            }
        }
        catch(...)
        {
            cout << "HighScore Data Corrupted, flushing saved scores" << endl;
            _highScores = std::vector<Score>(_maxSavedScores);
        }
    } else {_highScores = std::vector<Score>(_maxSavedScores);}

    std::sort(_highScores.begin(), _highScores.end());
    std::reverse(_highScores.begin(), _highScores.end());
}