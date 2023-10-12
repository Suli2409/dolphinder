#ifndef GAMEOVERSCREEN_H
#define GAMEOVERSCREEN_H
#include <SFML/Graphics.hpp>
#include <map>
#include <vector>
#include <memory>
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include "StateManager.h"
#include "State.h"
#include "MainMenu.h"
#include "Score.h"

class GameOverScreen : public State
{
public:
    /// @brief Constructor for GameOverScreen
    /// @param score The score to ascribe to the User
    /// @param winGame The Win/Loss Status of for the User
    GameOverScreen(int score, bool winGame);
    bool exit(){return true;}
    virtual bool start() override;
    virtual void update(sf::Time dt) override;
    virtual void handleEvents(sf::Event& event) override;
    virtual void handleInputs(sf::Keyboard::Key key, bool state) override;
    virtual void render() override;
private:
    typedef std::map<std::string, std::shared_ptr<AniText>> TextMap;
    typedef std::map<std::string, sf::Texture> TextureMap;
    typedef std::map<std::string, std::shared_ptr<AniSprite>> SpriteMap;
    typedef std::shared_ptr<Animatable> animatablePtr;
    typedef std::vector<animatablePtr> animationGroup;
    template <typename T>
    void drawObjects(std::map<std::string,T>& map);
    void addToAnimGroup(animationGroup& group, animatablePtr target);
    void persistScore();
    void loadPreviousScores();
    bool insertCurrentScore();
    void saveScoreList();
    sf::Font titleFont;
    TextMap textMap;
    TextureMap textures;
    SpriteMap sprites;
    StateManager* sm = StateManager::get();

    const float horizontalScreenSize = 1600.f;
    const float verticalScreenSize = 900.f;
    const int _maxSavedScores = 10;
    Score _currScore;
    bool _isWinner;
    const int _maxNameLength = 10;
    sf::View baseView{sf::Vector2f(horizontalScreenSize/2,verticalScreenSize/2),
        sf::Vector2f(horizontalScreenSize, verticalScreenSize)};
    
    sf::Color _instructionColour = sf::Color(86,176,255);
    sf::Color _borderColour = sf::Color(8,140,255);
    animationGroup _toWiggle;
    std::vector<Score> _highScores;

};
#endif

/// @class GameOverScreen
/// @brief A State shown to the Player after a game end condition