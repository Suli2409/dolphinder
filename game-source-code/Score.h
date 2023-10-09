#ifndef SCORE_H
#define SCORE_H
#include <string>

struct Score
{
    std::string _playerName = "EMPTY";
    int _playerScore = 0;
    bool operator<(const Score& rhs) const
    {
        return _playerScore < rhs._playerScore;
    }  
}; 

#endif