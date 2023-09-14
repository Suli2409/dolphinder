#include "GamePlay.h"
#define WINDOW_SIZE_X 1600
#define WINDOW_SIZE_Y 900
#define PLAYER_SPEED 100.f
#define PLAYER_DAMPING 0.9f
#define VERTICAL_SPEED 0.5f
#define PLAYER_SIZE 2.f

GamePlay::GamePlay() : player(Player(PLAYER_SPEED, PLAYER_DAMPING, PLAYER_SIZE, VERTICAL_SPEED, sf::Vector2f(0,0)))
{
    
}

bool GamePlay::start()
{
    view.setViewport(sf::FloatRect(0.f, 0.2f, 1.f, 0.8f));
    hudView.setViewport(sf::FloatRect(0.f, 0.f, 1.f, 0.2f));
    minimap.setViewport(sf::FloatRect(0.25f, 0.f, 0.5f, 0.2f));
    player.setBounds(bounds);
    eh.setBounds(bounds);
    hudBackground.setFillColor(sf::Color(8, 140, 255));
    hudBackground.setSize(sf::Vector2f(hudView.getSize().x, hudView.getSize().y));
    hudBackground.setOrigin(hudBackground.getSize()*0.5f);
    hudBackground.setPosition(horizontalBoundSize*2,0);

    auto borderSize = 10.f;
    minimapBackground.setFillColor(sf::Color::White);
    minimapBackground.setSize(sf::Vector2f(hudView.getSize().x * 0.5, hudView.getSize().y - 2*borderSize));
    minimapBackground.setOrigin(minimapBackground.getSize()*0.5f);
    minimapBackground.setPosition(horizontalBoundSize*2,0);
    minimapBackground.setOutlineThickness(borderSize);
    minimapBackground.setOutlineColor(sf::Color(150,150,150));
    for (auto i = 0; i < 10; i++)
    {
    eh.addEntity(std::make_unique<Enemy>(Enemy()));
    }
    return true;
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
    switch (key)
        {
        default:
            player.handleDirectionalInput(key,state);
            break;
        }
}

void GamePlay::render()
{
    sm->context.window->setView(view);
    player.drawPlayer(*(sm->context.window));
    sm->context.window->draw(eh);

    sm->context.window->setView(hudView);
    sm->context.window->draw(hudBackground);
    sm->context.window->draw(minimapBackground);

    sm->context.window->setView(minimap);
    player.drawPlayer(*(sm->context.window));
    sm->context.window->draw(eh);
}

void GamePlay::update(sf::Time dt)
{
    if(player.getPos().y >= -450 && player.getPos().y <= 450){
        view.setCenter(player.getPos().x,player.getPos().y);
    }
    view.setCenter(player.getPos().x,view.getCenter().y);
    player.update(dt);
    eh.update(dt);
}