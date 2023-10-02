#ifndef SCORESCREEN_H
#define SCORESCREEN_H
#include <SFML/Graphics.hpp>
#include <map>
#include <vector>
#include <memory>
#include <fstream>
#include <sstream>
#include "StateManager.h"
#include "State.h"
#include "MainMenu.h"

class ScoreScreen : public State
{
public:
    struct Score
    {
        std::string _playerName = "EMPTY";
        int _playerScore = 0;
        bool operator<(const Score& rhs) const
        {
            return _playerScore < rhs._playerScore;
        }  
    }; 
    ScoreScreen();
    bool exit(){return true;}
    virtual bool start() override;
    virtual void update(sf::Time dt) override;
    virtual void handleEvents(sf::Event& event) override;
    virtual void handleInputs(sf::Keyboard::Key key, bool state) override;
    virtual void render() override;
private:
    bool loadPreviousScores();
    sf::Font _titleFont;
    sf::Font _scoreFont;
    StateManager* sm = StateManager::get();

    const float horizontalScreenSize = 1600.f;
    const float verticalScreenSize = 900.f;
    const int _maxSavedScores = 10;
    const float _scoreSpacing = 100.f;
    const float _scrollSpeed = 10.f;
    sf::View baseView{sf::Vector2f(horizontalScreenSize/2,verticalScreenSize/2),
        sf::Vector2f(horizontalScreenSize, verticalScreenSize)};
    sf::View scrollingView{sf::Vector2f(0,0),
            sf::Vector2f(horizontalScreenSize, verticalScreenSize)};
    
    sf::Color _instructionColour = sf::Color(86,176,255);
    sf::Color _borderColour = sf::Color(8,140,255);
    sf::RectangleShape _headerBackground;
    std::vector<Score> _highScores;
    std::vector<std::shared_ptr<AniText>> _scoreTexts;
    std::shared_ptr<AniText> _titleText;
    std::shared_ptr<AniText> _scrollInstructions;

};
#endif