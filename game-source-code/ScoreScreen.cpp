#include "ScoreScreen.h"

ScoreScreen::ScoreScreen()
{}

bool ScoreScreen::start()
{
    _headerBackground.setSize(sf::Vector2f(horizontalScreenSize,250));
    _headerBackground.setOrigin(_headerBackground.getSize().x/2.f,0);
    _headerBackground.setPosition(sf::Vector2f(horizontalScreenSize/2.f,0));
    _headerBackground.setFillColor(sf::Color::White);
    _headerBackground.setOutlineThickness(8.f);
    _headerBackground.setOutlineColor(_borderColour);
    scrollingView.setCenter(0,_scoreSpacing);
    _titleFont.loadFromFile("resources/RobotInvaders.ttf");
    _scoreFont.loadFromFile("resources/RobotInvaders.ttf");
    _titleText = std::make_shared<AniText>("Scores:",_titleFont,160,sf::Vector2i(horizontalScreenSize/2,75),sf::Color::White);
    _titleText->setOutlineThickness(8.f);
    _titleText->setOutlineColor(_borderColour);
    _scrollInstructions = std::make_shared<AniText>("(Scroll using 'W' and 'S', Press Enter to return)",_titleFont,30,sf::Vector2i(horizontalScreenSize/2,200),sf::Color(150,150,150));

    loadPreviousScores();
    for(auto i = 0; i < _highScores.size(); i++){
        _scoreTexts.push_back(std::make_shared<AniText>(_highScores[i]._playerName + ": " + std::to_string(_highScores[i]._playerScore),_scoreFont,70,sf::Vector2i(0,_scoreSpacing*i),sf::Color::White));
    }
    return true;
}

void ScoreScreen::handleEvents(sf::Event& event)
{
    switch (event.type)
        {
        default:
            break;
        }
}

void ScoreScreen::handleInputs(sf::Keyboard::Key key, bool state)
{
    switch (key)
        {
        case sf::Keyboard::Key::Enter:
            if(!state){sm->setNextState(std::make_shared<MainMenu>());}
            break;
        default:
            break;
        }
}

void ScoreScreen::render()
{
    sm->context.window->setView(scrollingView);
    for(auto iter : _scoreTexts){ sm->context.window->draw(*iter); }

    sm->context.window->setView(baseView);
    sm->context.window->draw(_headerBackground);   
    sm->context.window->draw(*_titleText);
    sm->context.window->draw(*_scrollInstructions);
    sm->context.window->setView(sm->context.window->getDefaultView());
}

void ScoreScreen::update(sf::Time dt)
{   
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::W) && scrollingView.getCenter().y > _scoreSpacing){
        scrollingView.setCenter(0,scrollingView.getCenter().y - _scrollSpeed);
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::S) && scrollingView.getCenter().y < (_highScores.size() - 4) * _scoreSpacing){
        scrollingView.setCenter(0,scrollingView.getCenter().y + _scrollSpeed);
    }
}

bool ScoreScreen::loadPreviousScores()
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
            cout << "HighScore Data Corrupted" << endl;
            _highScores = std::vector<Score>(_maxSavedScores);
            return false;
        }
    } else {
        _highScores = std::vector<Score>(_maxSavedScores);
        return false;
    }

    std::sort(_highScores.begin(), _highScores.end());
    std::reverse(_highScores.begin(), _highScores.end());
    return true;
}