#include "GamePlay.h"
#define PLAYER_SPEED 100.f
#define PLAYER_DAMPING 0.9f
#define VERTICAL_SPEED 0.5f
#define PLAYER_SIZE 2.f

GamePlay::GamePlay() {}

bool GamePlay::start()
{   
    gameplayView.setViewport(sf::FloatRect(0.f, 0.2f, 1.f, 0.8f));
    baseView.setViewport(sf::FloatRect(0.f,0.f,1.f,1.f));

    rightScreen.create(rightView.getSize().x,verticalBoundSize,sf::ContextSettings{});
    leftScreen.create(leftView.getSize().x,verticalBoundSize,sf::ContextSettings{});
    
    buildHud();
    buildMinimap();
    buildWorldDecor();

    eh.setBounds(bounds);
    eh.addPlayer(std::make_unique<Player>(Player(PLAYER_SPEED, PLAYER_DAMPING, PLAYER_SIZE, VERTICAL_SPEED, sf::Vector2f(0,0))));
    return true;
}

void GamePlay::update(sf::Time dt)
{
    eh.update(dt);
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
            if(gameOver && !state)
                sm->setNextState(new MainMenu);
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
    leftScreen.clear();
    leftScreen.setView(leftView);
    leftScreen.draw(surfaceWater);
    leftScreen.draw(seaFloor);
    er.drawEntities(eh,leftScreen);
    leftScreen.display();
    leftWrap.setTexture(&leftScreen.getTexture());

    rightScreen.clear();
    rightScreen.setView(rightView);
    rightScreen.draw(surfaceWater);
    rightScreen.draw(seaFloor);
    er.drawEntities(eh,rightScreen);
    rightScreen.display();
    rightWrap.setTexture(&rightScreen.getTexture());

    sm->context.window->clear();
    sm->context.window->setView(gameplayView);
    sm->context.window->draw(surfaceWater);
    sm->context.window->draw(seaFloor);
    sm->context.window->draw(rightWrap);
    sm->context.window->draw(leftWrap);
    er.drawEntities(eh,*(sm->context.window));
    sm->context.window->draw(waterFilm);
 
    //TODO: Make minimap rendering less intensive/specific icons
    sm->context.window->setView(minimapView);
    sm->context.window->draw(seaFloor);
    sm->context.window->draw(surfaceWater);
    er.drawEntities(eh,*(sm->context.window));
    sm->context.window->draw(minimapActiveBorder);

    sm->context.window->setView(baseView);
    sm->context.window->draw(hudBackground);
    sm->context.window->draw(minimapBackground);
    for(auto shieldIcon = 0; shieldIcon < eh.getPlayer().getShieldCount();shieldIcon++){
        sm->context.window->draw(_shieldIcons[shieldIcon]);
    }

    //GameOver Handling
    sm->context.window->setView(baseView);
    if(gameOver){
        sm->context.window->draw(gameOverText);
    }
    sm->context.window->setView(sm->context.window->getDefaultView());
}

void GamePlay::cameraFollow()
{
    auto windowSize = gameplayView.getSize();
    auto playerPosition = eh.getPlayer().getPos();
    minimapActiveBorder.setPosition(gameplayView.getCenter().x,0.f);

    if(eh.getPlayer().getAlive()){
    // gameplayView.setCenter((playerPosition.x >= -(horizontalBoundSize / 2 - windowSize.x / 2) && playerPosition.x <= (horizontalBoundSize / 2 - windowSize.x / 2)) ? playerPosition.x : gameplayView.getCenter().x,
    //                (playerPosition.y >= -(verticalBoundSize / 2 - windowSize.y / 2) && playerPosition.y <= (verticalBoundSize / 2 - windowSize.y / 2)) ? playerPosition.y : gameplayView.getCenter().y);
    gameplayView.setCenter(playerPosition.x,0.f);
    }
}

void GamePlay::gameOverSequence(sf::Time dt)
{
    // GameOver Handling
    if (!eh.getPlayer().getAlive())
    {   gameplayView.move((eh.getPlayer().getPos().x - gameplayView.getCenter().x) * dt.asSeconds(), (eh.getPlayer().getPos().y - gameplayView.getCenter().y) * dt.asSeconds());
        if (gameplayView.getRotation() < 30.f)
                gameplayView.rotate(5.f * dt.asSeconds());
        if (gameplayView.getSize().x > 500.f)
                gameplayView.zoom(0.99f);
        gameOver = true;
        gameOverText.colourLerp(sf::Color::Red, sf::Color::Blue, 5.f, dt);
    }

    if(eh.getAllEnemiesDead()){
        gameplayView.move((eh.getPlayer().getPos().x - gameplayView.getCenter().x) * dt.asSeconds(), (eh.getPlayer().getPos().y - gameplayView.getCenter().y) * dt.asSeconds());
        if (gameplayView.getSize().x > 500.f)
                gameplayView.zoom(0.99f);

        if(!gameOver)
            gameOverText = AniText("YOU WIN - Press ENTER to return",titleFont,80,sf::Vector2i(baseView.getSize().x/2.f,baseView.getSize().y/2), sf::Color::White);        
        gameOver = true;
        gameOverText.colourLerp(sf::Color::Green, sf::Color::Blue, 5.f, dt);
    }
}

void GamePlay::buildWorldDecor()
{
    seaFloorTexture.loadFromFile("resources/seaFloor.png");
    seaFloorTexture.setRepeated(true);
    seaFloor.setTexture(&seaFloorTexture, false);
    seaFloor.setTextureRect(sf::IntRect(0,0,horizontalBoundSize ,seaFloorTexture.getSize().y));
    seaFloor.setSize(sf::Vector2f(horizontalBoundSize + seaFloorTexture.getSize().x*2,seaFloorTexture.getSize().y));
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

    leftWrap.setSize(sf::Vector2f(leftScreen.getSize().x,leftScreen.getSize().y));
    leftWrap.setOrigin(leftWrap.getSize().x,leftWrap.getSize().y);
    leftWrap.setPosition(-horizontalBoundSize/2,verticalBoundSize/2);

    rightWrap.setSize(sf::Vector2f(rightScreen.getSize().x,rightScreen.getSize().y));
    rightWrap.setOrigin(0,rightWrap.getSize().y);
    rightWrap.setPosition(horizontalBoundSize/2,verticalBoundSize/2);
}

void GamePlay::buildMinimap()
{
    minimapView.setViewport(sf::FloatRect(0.25f, 0.f, 0.5f, 0.2f));
    auto borderSize = 5.f;
    minimapBackground.setFillColor(waterColour);
    minimapBackground.setSize(sf::Vector2f(baseView.getSize().x / 2.f - borderSize*2, baseView.getSize().y * 0.2f - borderSize*2));
    minimapBackground.setOrigin(minimapBackground.getSize()*0.5f);
    minimapBackground.setPosition(baseView.getSize().x / 2.f,baseView.getSize().y*0.2 / 2.f);
    minimapBackground.setOutlineThickness(borderSize);
    minimapBackground.setOutlineColor(sf::Color::Blue);

    auto activeBorderSize = 20.f;
    minimapActiveBorder.setSize(gameplayView.getSize()-sf::Vector2f{activeBorderSize,activeBorderSize});
    minimapActiveBorder.setOrigin(minimapActiveBorder.getSize()*0.5f);
    minimapActiveBorder.setFillColor(sf::Color{0,0,0,0});
    minimapActiveBorder.setOutlineThickness(activeBorderSize);
    minimapActiveBorder.setOutlineColor(sf::Color::White);
    minimapActiveBorder.setPosition(gameplayView.getCenter());
}

void GamePlay::buildHud()
{
    auto borderSize = 5.f;
    hudView.setViewport(sf::FloatRect(0.f, 0.f, 1.f, 0.2f));
    hudBackground.setFillColor(sf::Color::Transparent);
    hudBackground.setSize(sf::Vector2f(baseView.getSize().x - borderSize*2, baseView.getSize().y * 0.2f - borderSize*2));
    hudBackground.setPosition(borderSize,borderSize);
    hudBackground.setOutlineThickness(borderSize);
    hudBackground.setOutlineColor(sf::Color::Blue);

    _shieldTexture.loadFromFile("resources/Bubble.png");
    _shieldIcons.push_back(AniSprite(_shieldTexture,sf::Vector2f(1,1),sf::Vector2f(110,baseView.getSize().y * 0.2f / 2.f),sf::Color::White));
    _shieldIcons.push_back(AniSprite(_shieldTexture,sf::Vector2f(1,1),sf::Vector2f(200,baseView.getSize().y * 0.2f / 2.f),sf::Color::White));
    _shieldIcons.push_back(AniSprite(_shieldTexture,sf::Vector2f(1,1),sf::Vector2f(290,baseView.getSize().y * 0.2f / 2.f),sf::Color::White));
    titleFont.loadFromFile("resources/RobotInvaders.ttf");
    gameOverText = AniText("PRESS ENTER TO RETURN",titleFont,60,sf::Vector2i(800,baseView.getSize().y-100), sf::Color::White);
}