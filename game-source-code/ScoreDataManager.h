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
    /// @brief Persists a new score.
    /// @param score The score to be persisted.
    void persistScore(Score score);
    /// @brief Retrieves the list of high scores.
    /// @return A vector of Score objects representing the high scores.
    std::vector<Score> getScoreList();
private:
    void loadPreviousScores();
    bool insertCurrentScore(Score newscore);
    void saveScoreList();

    const int _maxSavedScores = 10;
    std::vector<Score> _highScores;
};

#endif

/// @class ScoreDataManager
/// @brief Manages the persistence and retrieval of high scores.