#include "GamePlay.h"

GamePlay::GamePlay() {}

bool GamePlay::start()
{   
    gameplayView.setViewport(sf::FloatRect(0.f, 1 - _gameViewRatio, 1.f, _gameViewRatio));
    _worldView.setViewport(sf::FloatRect(0.f,0.f,1.f,1.f));
    hudView.setViewport(sf::FloatRect(0.f,0.f,1.f,1.f));

    _gameRenderTexture.create(_worldView.getSize().x,verticalBoundSize);

    _scoreClock.restart();

    buildHud();
    buildWorldDecor();
    buildMinimap();
    return true;
}

void GamePlay::update(sf::Time dt)
{
    eh.update(dt);
    scoreUpdate(dt);
    cameraFollow();
    gameOverSequence(dt);
    _shieldIcons[eh.getPlayer().getShieldCount()-1].setScale(eh.getPlayer().getShieldRemaining(),eh.getPlayer().getShieldRemaining());
}

void GamePlay::handleEvents(sf::Event& event)
{
    switch (event.type)
        {
        default:
            break;
        }
}

void GamePlay::handleInputs(sf::Keyboard::Key key, bool state)
{
    
    eh.getPlayer().movePlayer(Player::Direction::Up, sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W));
    eh.getPlayer().movePlayer(Player::Direction::Left, sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A));
    eh.getPlayer().movePlayer(Player::Direction::Down, sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S));
    eh.getPlayer().movePlayer(Player::Direction::Right, sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D));
    eh.getPlayer().aimPlayer(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right), sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left));
    eh.getPlayer().fireLaser(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space));
    //Event based
    switch (key)
        {
        case sf::Keyboard::Key::Enter:
            if(_gameOver && !state)
                _isContinued = true;
            break;
        case sf::Keyboard::Key::LShift:
            eh.getPlayer().activateShield();
            break;
        default:
            break;
        }
}

void GamePlay::render()
{
    renderEntities();
    renderGameView();
    renderMiniMap();
    renderHUD();
    //GameOver Handling
    sm->context.window->setView(hudView);
    if(_gameOver)
        sm->context.window->draw(gameOverText);
    sm->context.window->setView(sm->context.window->getDefaultView());
}

void GamePlay::renderEntities()
{
    _gameRenderTexture.clear(sf::Color::Transparent);
    _gameRenderTexture.setView(_worldView);
    er.drawEntities(eh.getEntities(),_gameRenderTexture);
    _gameRenderTexture.display();
}

void GamePlay::renderGameView()
{
    sm->context.window->clear();
    sm->context.window->setView(gameplayView);
    sm->context.window->draw(surfaceWater);
    sm->context.window->draw(seaFloor);
    sm->context.window->draw(_gameView);
    sm->context.window->draw(rightWrap);
    sm->context.window->draw(leftWrap);
    sm->context.window->draw(waterFilm);
}

void GamePlay::renderHUD()
{
    sm->context.window->setView(hudView);
    sm->context.window->draw(hudBackground);
    sm->context.window->draw(minimapBackground);
    for(auto shieldIcon = 0; shieldIcon < eh.getPlayer().getShieldCount();shieldIcon++){
        sm->context.window->draw(_shieldIcons[shieldIcon]);
    }
    _oxygenIndicator.setScale(eh.getPlayer().getOxygenRemaining(),1.f);
    
    sm->context.window->draw(_oxygenIndicator);
    sm->context.window->draw(_oxygenIndicatorBorder);
    sm->context.window->draw(_scoreText);
    sm->context.window->draw(_scoreAdderText);
}

void GamePlay::renderMiniMap()
{
    sm->context.window->setView(minimapView);
    sm->context.window->draw(minimapFloor);
    sm->context.window->draw(surfaceWater);
    er.drawMiniEntities(eh.getEntities(),*(sm->context.window));
    sm->context.window->draw(minimapActiveBorder);
}

void GamePlay::cameraFollow()
{
    auto windowSize = gameplayView.getSize();
    auto playerPosition = eh.getPlayer().getPos();
    minimapActiveBorder.setPosition(gameplayView.getCenter().x,0.f);

    if(eh.getPlayer().getAlive()){
        gameplayView.setCenter(playerPosition.x,0.f);
    }
}

void GamePlay::gameOverSequence(sf::Time dt)
{
    if(eh.checkEnemiesDepleted()){
        gameplayView.move((eh.getPlayer().getPos().x - gameplayView.getCenter().x) * dt.asSeconds(), (eh.getPlayer().getPos().y - gameplayView.getCenter().y) * dt.asSeconds());
        if (gameplayView.getSize().x > _gameOverMaxZoom)
                gameplayView.zoom(_gameOverZoom);

        if(!_gameOver)
            gameOverText = AniText("YOU WIN - Press ENTER to continue",titleFont,80,sf::Vector2i(hudView.getSize().x/2.f,hudView.getSize().y/2), sf::Color::White);        
        _gameOver = true;
        if(_isContinued){
            sm->setNextState(std::make_shared<GameOverScreen>(GameOverScreen{static_cast<int>(_maxScore/_scoreClock.getElapsedTime().asSeconds()) + eh.getScore(),true}));
        }
        gameplayView.setCenter(eh.getPlayer().getPos());
        gameOverText.colourLerp(sf::Color::Green, sf::Color::Blue, 5.f, dt);
        return;
    }
    // GameOver Handling
    if (!eh.getPlayer().getAlive())
    {   gameplayView.move((eh.getPlayer().getPos().x - gameplayView.getCenter().x) * dt.asSeconds(), (eh.getPlayer().getPos().y - gameplayView.getCenter().y) * dt.asSeconds());
        if (gameplayView.getRotation() < _gameOverRotation)
                gameplayView.rotate(5.f * dt.asSeconds());
        if (gameplayView.getSize().x > _gameOverMaxZoom){
                gameplayView.zoom(_gameOverZoom);
        }
        _gameOver = true;
        if(_isContinued){
            sm->setNextState(std::make_shared<GameOverScreen>(GameOverScreen{eh.getScore()/100,false}));
        }
        gameOverText.colourLerp(sf::Color::Red, sf::Color::Blue, 5.f, dt);
    }
}

void GamePlay::buildWorldDecor()
{
    seaFloorTexture.loadFromFile("resources/seaFloor.png");
    seaFloorTexture.setRepeated(true);
    seaFloor.setTexture(&seaFloorTexture, false);
    //Allows for the texture to tile seamless at the boundary edges, such that wrapping is also seamless
    seaFloor.setTextureRect(sf::IntRect(0,0,(div(horizontalBoundSize*2,seaFloorTexture.getSize().x).quot + 1)*seaFloorTexture.getSize().x,seaFloorTexture.getSize().y));
    seaFloor.setSize(sf::Vector2f(horizontalBoundSize*2,seaFloorTexture.getSize().y));
    seaFloor.setOrigin(seaFloor.getSize()/2.f);
    seaFloor.setPosition(0 ,verticalBoundSize/2 - seaFloor.getSize().y/3);
    seaFloor.setFillColor(floorColour);

    waterFilm.setFillColor(waterColour);
    waterFilm.setSize(sf::Vector2f(horizontalBoundSize*2,verticalBoundSize));
    waterFilm.setOrigin(waterFilm.getSize()/2.f);
    waterFilm.setPosition(0,surfaceOffset);

    surfaceWater.setFillColor(skyColour);
    surfaceWater.setSize(sf::Vector2f(horizontalBoundSize*2,verticalBoundSize));
    surfaceWater.setOrigin(sf::Vector2f(surfaceWater.getSize().x/2.f,surfaceWater.getSize().y));
    surfaceWater.setPosition(0,-verticalBoundSize/2 + surfaceOffset);

    _gameView.setSize(sf::Vector2f(horizontalBoundSize + (_renderWrapTolerance * 2.f),verticalBoundSize));
    _gameView.setOrigin(_gameView.getSize()/2.f);
    _gameView.setPosition(0,0);

    leftWrap.setSize(sf::Vector2f(horizontalScreenSize,verticalBoundSize));
    leftWrap.setOrigin(leftWrap.getSize().x,leftWrap.getSize().y/2.f);
    leftWrap.setPosition(-horizontalBoundSize/2 + _renderWrapTolerance,0);

    rightWrap.setSize(sf::Vector2f(horizontalScreenSize,verticalBoundSize));
    rightWrap.setOrigin(0,rightWrap.getSize().y/2);
    rightWrap.setPosition(horizontalBoundSize/2 - _renderWrapTolerance,0);

    _gameView.setTexture(&_gameRenderTexture.getTexture());
    _gameRenderTexture.setRepeated(true);
    _gameView.setTextureRect(sf::IntRect(0,0,horizontalBoundSize + _renderWrapTolerance * 2, verticalBoundSize));
    rightWrap.setTexture(&_gameRenderTexture.getTexture());
    rightWrap.setTextureRect(sf::IntRect(0,0,horizontalScreenSize, verticalBoundSize));
    leftWrap.setTexture(&_gameRenderTexture.getTexture());
    leftWrap.setTextureRect(sf::IntRect(_gameRenderTexture.getTexture().getSize().x - horizontalScreenSize,0,horizontalScreenSize, verticalBoundSize));
}

void GamePlay::buildMinimap()
{
    minimapView.setViewport(sf::FloatRect(0.25f, 0.f, 0.5f, 0.2f));
    auto borderSize = 5.f;
    minimapBackground.setFillColor(waterColour);
    minimapBackground.setSize(sf::Vector2f(hudView.getSize().x / 2.f - borderSize*2, hudView.getSize().y * 0.2f - borderSize*2));
    minimapBackground.setOrigin(minimapBackground.getSize()*0.5f);
    minimapBackground.setPosition(hudView.getSize().x / 2.f,hudView.getSize().y*0.2 / 2.f);
    minimapBackground.setOutlineThickness(borderSize);
    minimapBackground.setOutlineColor(sf::Color::Blue);

    auto activeBorderSize = 20.f;
    minimapActiveBorder.setSize(gameplayView.getSize()-sf::Vector2f{activeBorderSize,activeBorderSize});
    minimapActiveBorder.setOrigin(minimapActiveBorder.getSize()*0.5f);
    minimapActiveBorder.setFillColor(sf::Color::Transparent);
    minimapActiveBorder.setOutlineThickness(activeBorderSize);
    minimapActiveBorder.setOutlineColor(sf::Color::White);
    minimapActiveBorder.setPosition(gameplayView.getCenter());

    minimapFloor.setSize(sf::Vector2f(horizontalBoundSize*2,verticalBoundSize * (1 - _gameViewRatio)));
    minimapFloor.setOrigin(minimapFloor.getSize()/2.f);
    minimapFloor.setPosition(0 ,verticalBoundSize/2 - minimapFloor.getSize().y/3);
    minimapFloor.setFillColor(floorColour);
}

void GamePlay::buildHud()
{
    auto borderSize = 5.f;
    hudBackground.setFillColor(sf::Color::Transparent);
    hudBackground.setSize(sf::Vector2f(hudView.getSize().x - borderSize*2, hudView.getSize().y * (1.f - _gameViewRatio) - borderSize*2));
    hudBackground.setPosition(borderSize,borderSize);
    hudBackground.setOutlineThickness(borderSize);
    hudBackground.setOutlineColor(sf::Color::Blue);

    auto oxygenSize = 30.f;
    _oxygenIndicator.setSize(sf::Vector2f((hudView.getSize().x / 4.f) - (borderSize * 4.f) ,oxygenSize));
    _oxygenIndicator.setOrigin(0,_oxygenIndicator.getGlobalBounds().getSize().y/2);
    _oxygenIndicator.setPosition(borderSize * 2.5f, hudView.getSize().y * (1.f - _gameViewRatio) * 0.2f);
    _oxygenIndicator.setFillColor(sf::Color::Cyan);

    _oxygenIndicatorBorder.setSize(sf::Vector2f((hudView.getSize().x / 4.f) - (borderSize * 4.f) ,oxygenSize));
    _oxygenIndicatorBorder.setOrigin(0,_oxygenIndicatorBorder.getGlobalBounds().getSize().y/2);
    _oxygenIndicatorBorder.setPosition(borderSize * 2.5f, hudView.getSize().y * (1.f - _gameViewRatio) * 0.2f);
    _oxygenIndicatorBorder.setOutlineThickness(borderSize);
    _oxygenIndicatorBorder.setOutlineColor(sf::Color::White);
    _oxygenIndicatorBorder.setFillColor(sf::Color::Transparent);

    _shieldTexture.loadFromFile("resources/Bubble.png");
    _shieldIcons.push_back(AniSprite(_shieldTexture,sf::Vector2f(1,1),sf::Vector2f(110,hudView.getSize().y * (1.f - _gameViewRatio) * 5/8.f),sf::Color::White));
    _shieldIcons.push_back(AniSprite(_shieldTexture,sf::Vector2f(1,1),sf::Vector2f(200,hudView.getSize().y * (1.f - _gameViewRatio) * 5/8.f),sf::Color::White));
    _shieldIcons.push_back(AniSprite(_shieldTexture,sf::Vector2f(1,1),sf::Vector2f(290,hudView.getSize().y * (1.f - _gameViewRatio) * 5/8.f),sf::Color::White));
    titleFont.loadFromFile("resources/RobotInvaders.ttf");
    gameOverText = AniText("Press ENTER to continue",titleFont,60,sf::Vector2i(800,hudView.getSize().y-100), sf::Color::White);
    _scoreText = AniText("0",titleFont,60,sf::Vector2i(1400,hudView.getSize().y * (1.f - _gameViewRatio) * 0.5f), sf::Color::White);
    _scoreAdderText = AniText("",titleFont,40,sf::Vector2i(1450,hudView.getSize().y * (1.f - _gameViewRatio) * 0.2f), sf::Color::White);
}

void GamePlay::scoreUpdate(sf::Time dt)
{
    auto currentScore = eh.getScore();
    if(currentScore > _pastScore){
        _scoreText.setString(std::to_string(currentScore));
        _scoreAdderText.setString("+" + std::to_string(currentScore - _pastScore));
        _scoreAdderText.setFillColor(sf::Color::Green);
    }
    if(currentScore < _pastScore){
        _scoreText.setString(std::to_string(currentScore));
        _scoreAdderText.setString("-" + std::to_string(_pastScore - currentScore));
        _scoreAdderText.setFillColor(sf::Color::Red);
    }
    _pastScore = currentScore;
    _scoreText.realign(AniText::Align::Centre);
    _scoreAdderText.colourLerp(sf::Color::Transparent,sf::Color::Transparent,1.f,dt);
}