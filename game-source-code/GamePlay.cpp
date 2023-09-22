#include "GamePlay.h"
#define PLAYER_SPEED 100.f
#define PLAYER_DAMPING 0.9f
#define VERTICAL_SPEED 0.5f
#define PLAYER_SIZE 2.f

GamePlay::GamePlay() {}

bool GamePlay::start()
{   
    view.setViewport(sf::FloatRect(0.f, 0.2f, 1.f, 0.8f));

    buildHud();
    buildMinimap();
    buildWorldDecor();

    eh.setBounds(bounds);
    eh.addPlayer(std::make_unique<Player>(Player(PLAYER_SPEED, PLAYER_DAMPING, PLAYER_SIZE, VERTICAL_SPEED, sf::Vector2f(0,0))));
    //Demonstrative of entity handling
    for (auto i = 0; i < 20; i++)
    {
    eh.addEntity(std::make_unique<Enemy>(Enemy()));
    }
    return true;
}

void GamePlay::update(sf::Time dt)
{
    eh.update(dt);
    cameraFollow();
    gameOverSequence(dt);

     if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)){
            eh.getPlayer().fireLaser();
        }

        eh.getPlayer().movePlayer(Player::Direction::Up, sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W));
        eh.getPlayer().movePlayer(Player::Direction::Left, sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A));
        eh.getPlayer().movePlayer(Player::Direction::Down, sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S));
        eh.getPlayer().movePlayer(Player::Direction::Right, sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D));
        eh.getPlayer().aimPlayer(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right), sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left));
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
    //Event based
    switch (key)
        {
        case sf::Keyboard::Key::Enter:
            if(gameOver && !state)
                sm->setNextState(new MainMenu);
            break;
        default:
            break;
        }
}

void GamePlay::render()
{
    sm->context.window->clear();
    sm->context.window->setView(view);
    sm->context.window->draw(surfaceWater);
    sm->context.window->draw(seaFloor);
    er.drawEntities(eh,*(sm->context.window));
    sm->context.window->draw(waterFilm);

    sm->context.window->setView(hudView);
    sm->context.window->draw(hudBackground);
    sm->context.window->draw(minimapBackground);

    //TODO: Make minimap rendering less intensive/specific icons
    sm->context.window->setView(minimapView);
    er.drawEntities(eh,*(sm->context.window));
    //GameOver Handling
    sm->context.window->setView(sm->context.window->getDefaultView());
    if(gameOver){
        sm->context.window->draw(gameOverText);
    }
}

void GamePlay::cameraFollow()
{
    auto windowSize = sm->context.window->getSize();
    auto playerPosition = eh.getPlayer().getPos();

    view.setCenter((playerPosition.x >= -(horizontalBoundSize / 2 - windowSize.x / 2) && playerPosition.x <= (horizontalBoundSize / 2 - windowSize.x / 2)) ? playerPosition.x : view.getCenter().x,
                   (playerPosition.y >= -(verticalBoundSize / 2 - windowSize.y / 3) && playerPosition.y <= (verticalBoundSize / 2 - windowSize.y / 2 * 0.8)) ? playerPosition.y : view.getCenter().y);
}

void GamePlay::gameOverSequence(sf::Time dt)
{
    // GameOver Handling
    if (!eh.getPlayer().getAlive())
    {
        if (view.getRotation() < 30.f)
                view.rotate(5.f * dt.asSeconds());
        if (view.getSize().x > 500.f)
                view.zoom(0.99f);
        gameOver = true;
        gameOverText.colourLerp(sf::Color::Red, sf::Color::Blue, 5.f, dt);
    }
}

void GamePlay::buildWorldDecor()
{
    seaFloorTexture.loadFromFile("resources/seaFloor.png");
    seaFloorTexture.setRepeated(true);
    seaFloor.setTexture(&seaFloorTexture, false);
    seaFloor.setTextureRect(sf::IntRect(0,0,horizontalBoundSize + seaFloorTexture.getSize().x*2,seaFloorTexture.getSize().y));
    seaFloor.setSize(sf::Vector2f(horizontalBoundSize + seaFloorTexture.getSize().x*2,seaFloorTexture.getSize().y));
    seaFloor.setOrigin(seaFloor.getSize()/2.f);
    seaFloor.setPosition(0 ,verticalBoundSize/2 - seaFloor.getSize().y/2);

    waterFilm.setFillColor(waterColour);
    waterFilm.setSize(sf::Vector2f(horizontalBoundSize*2,verticalBoundSize));
    waterFilm.setOrigin(waterFilm.getSize()/2.f);
    waterFilm.setPosition(0,surfaceOffset);

    surfaceWater.setFillColor(skyColour);
    surfaceWater.setSize(sf::Vector2f(horizontalBoundSize*2,verticalBoundSize));
    surfaceWater.setOrigin(sf::Vector2f(surfaceWater.getSize().x/2.f,surfaceWater.getSize().y));
    surfaceWater.setPosition(0,-verticalBoundSize/2 + surfaceOffset);
}

void GamePlay::buildMinimap()
{
    minimapView.setViewport(sf::FloatRect(0.25f, 0.f, 0.5f, 0.2f));
    auto borderSize = 10.f;
    minimapBackground.setFillColor(waterColour);
    minimapBackground.setSize(sf::Vector2f(hudView.getSize().x * 0.5, hudView.getSize().y - 2*borderSize));
    minimapBackground.setOrigin(minimapBackground.getSize()*0.5f);
    minimapBackground.setPosition(horizontalBoundSize*2,0);
    minimapBackground.setOutlineThickness(borderSize);
    minimapBackground.setOutlineColor(sf::Color::Black);
}

void GamePlay::buildHud()
{
    hudView.setViewport(sf::FloatRect(0.f, 0.f, 1.f, 0.2f));
    hudBackground.setFillColor(sf::Color::Transparent);
    hudBackground.setSize(sf::Vector2f(hudView.getSize().x, hudView.getSize().y));
    hudBackground.setOrigin(hudBackground.getSize()*0.5f);
    hudBackground.setPosition(horizontalBoundSize*2,0);

    titleFont.loadFromFile("resources/RobotInvaders.ttf");
    gameOverText = AniText("PRESS ENTER TO RETURN",titleFont,60,sf::Vector2i(view.getSize().x/2,view.getSize().y), sf::Color::White);
}