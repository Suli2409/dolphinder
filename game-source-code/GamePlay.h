#ifndef GAMEPLAY_H
#define GAMEPLAY_H
#include <SFML/Graphics.hpp>
#include <string>
#include <memory>

#include "Player.h"
#include "StateManager.h"
#include "EntityHandler.h"
#include "EntityRenderer.h"
#include "Entity.h"
#include "Enemy.h"
#include "State.h"
#include "GameOverScreen.h"
#include "AniText.h"
#include "AniSprite.h"

class GamePlay : public State

{
public:
    GamePlay();
    bool exit(){return true;}
    virtual bool start() override;
    virtual void update(sf::Time dt) override;
    virtual void handleEvents(sf::Event& event) override;
    virtual void handleInputs(sf::Keyboard::Key key, bool state) override;
    virtual void render() override;
private:
    StateManager* sm = StateManager::get();
    EntityHandler eh;
    EntityRenderer er;

    const float _playerSpeed = 100.f;
    const float _playerDamping = 0.9f;
    const float _verticalSpeedRatio = 0.5f;
    const float _playerSize = 2.f;
    //This gives a 0,0 centred coordinate system with bounds on either side
    const float horizontalScreenSize = 1600.f;
    const float verticalScreenSize = 900.f;
    const float horizontalBoundSize = 6400.f;
    const float _gameViewRatio = 0.8f;
    const float verticalBoundSize = verticalScreenSize * _gameViewRatio;
    const float surfaceOffset = 60.f;
    const float _renderWrapTolerance = 200.f;
    sf::FloatRect _bounds{-horizontalBoundSize/2,-verticalBoundSize/2,horizontalBoundSize,verticalBoundSize};

    sf::View gameplayView{sf::Vector2f(0,0),
        sf::Vector2f(horizontalScreenSize, verticalBoundSize)};
    sf::View decorView{sf::Vector2f(0,0),
        sf::Vector2f(horizontalScreenSize*2, verticalBoundSize)};
    sf::View rightView{sf::Vector2f(-horizontalBoundSize/2 + horizontalScreenSize/2 - _renderWrapTolerance/2, 0),
        sf::Vector2f(horizontalScreenSize + _renderWrapTolerance, verticalBoundSize)};
    sf::View leftView{sf::Vector2f(horizontalBoundSize/2 - horizontalScreenSize/2 + _renderWrapTolerance/2, 0),
        sf::Vector2f(horizontalScreenSize + _renderWrapTolerance, verticalBoundSize)};
    sf::View minimapView{sf::Vector2f(0,0),
        sf::Vector2f(horizontalBoundSize, verticalBoundSize)};
    sf::View hudView{sf::Vector2f(horizontalScreenSize/2,verticalScreenSize/2),
        sf::Vector2f(horizontalScreenSize, verticalScreenSize)};
    sf::RectangleShape hudBackground;
    sf::RectangleShape minimapBackground;
    sf::RectangleShape minimapActiveBorder;

    const sf::Color waterColour{0, 216, 255, 50}; //Semi-Transparent Blue
    const sf::Color skyColour{116, 205, 237};
    const sf::Color floorColour{255, 189, 38};
    sf::Texture seaFloorTexture;
    sf::RectangleShape seaFloor;
    sf::RectangleShape waterFilm;
    sf::RectangleShape surfaceWater;
    sf::RectangleShape minimapFloor;

    sf::RectangleShape leftWrap;
    sf::RectangleShape rightWrap;
    sf::RenderTexture leftScreen;
    sf::RenderTexture rightScreen;

    AniText gameOverText;
    AniText _scoreText;
    AniText _scoreAdderText;
    std::vector<AniSprite> _shieldIcons;
    sf::Font titleFont;
    sf::Texture _shieldTexture;
    sf::RectangleShape _oxygenIndicator;
    sf::RectangleShape _oxygenIndicatorBorder;
    
    bool _gameOver = false;
    bool _isContinued = false;
    const float _gameOverRotation = 30.f;
    const float _gameOverMaxZoom = 500.f;
    const float _gameOverZoom = 0.99;

    const int _maxScore = 1000;
    sf::Clock _scoreClock;
    int _pastScore = 0;

    void cameraFollow();
    void scoreUpdate(sf::Time dt);
    void gameOverSequence(sf::Time dt);
    void renderToWrap(sf::RenderTexture& target, sf::View& view);
    void renderGameView();
    void renderHUD();
    void renderMiniMap();

    void buildWorldDecor();
    void buildHud();
    void buildMinimap();
};
#endif