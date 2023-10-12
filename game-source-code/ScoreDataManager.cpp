#include "ScoreDataManager.h"

ScoreDataManager::ScoreDataManager()
{
    loadPreviousScores();
}
ScoreDataManager::~ScoreDataManager(){}

void ScoreDataManager::persistScore(Score score)
{
    insertCurrentScore(score);
    saveScoreList();
}

std::vector<Score> ScoreDataManager::getScoreList()
{
    return _highScores;
}

void ScoreDataManager::saveScoreList()
{
    using namespace std;
    ofstream scoreFile;
    scoreFile.open("resources/high_scores.txt", std::ofstream::out | std::ofstream::trunc);
    for(auto iter : _highScores){
        scoreFile << to_string(iter._playerScore) + "," + iter._playerName + "\n";
    }
}

bool ScoreDataManager::insertCurrentScore(Score newscore)
{
    auto pos = std::find_if(_highScores.begin(), _highScores.end(), [newscore](auto score) {
    return score < newscore;
    });

    _highScores.insert(pos, newscore);
    _highScores.pop_back();
    return true;
}

void ScoreDataManager::loadPreviousScores()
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