#ifndef SCOREDATAMANAGER_H
#define SCOREDATAMANAGER_H
#include "Score.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

class ScoreDataManager
{
public:
    ScoreDataManager();
    ~ScoreDataManager();
    void persistScore(Score score);
    std::vector<Score> getScoreList();
private:
    void loadPreviousScores();
    bool insertCurrentScore(Score newscore);
    void saveScoreList();

    const int _maxSavedScores = 10;
    std::vector<Score> _highScores;
};

#endif