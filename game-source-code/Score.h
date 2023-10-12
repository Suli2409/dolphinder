#ifndef SCORE_H
#define SCORE_H
#include <string>

/// @brief Score and Player name storage unit with comparison handling
/// @struct Score
struct Score
{
    /// The player's name.
    std::string _playerName = "EMPTY";

    /// The player's score.
    int _playerScore = 0;

    /// @brief Comparison operator for Score objects.
    /// @param rhs The right-hand side Score object for comparison.
    /// @return True if the player's score is less than the right-hand side score, false otherwise.
    bool operator<(const Score& rhs) const
    {
        return _playerScore < rhs._playerScore;
    }  
}; 

#endif