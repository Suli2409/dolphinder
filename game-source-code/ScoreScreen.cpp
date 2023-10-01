#include "ScoreScreen.h"

ScoreScreen::ScoreScreen()
{
    loadPreviousScores();
}

bool ScoreScreen::start()
{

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
        case sf::Keyboard::Key::BackSpace:
            break;
        case sf::Keyboard::Key::Enter:
            if(!state){sm->setNextState(new MainMenu);}
        default:
            break;
        }
}

void ScoreScreen::render()
{
    sm->context.window->setView(baseView);
    drawObjects(sprites);
    drawObjects(textMap);
}

void ScoreScreen::update(sf::Time dt)
{   

}

template <typename T>
void ScoreScreen::drawObjects(std::map<std::string, T>& map)
{
    for (auto iter : map)
        sm->context.window->draw(*(iter.second));
    
}

void ScoreScreen::addToAnimGroup(animationGroup& group, animatablePtr target)
{
    group.push_back(target);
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
        }
    } else {_highScores = std::vector<Score>(_maxSavedScores);}

    std::sort(_highScores.begin(), _highScores.end());
    std::reverse(_highScores.begin(), _highScores.end());
}