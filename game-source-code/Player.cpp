#include "Player.h"

Player::Player() : movementSpeed{1.0f}{}

Player::Player(float speed) : movementSpeed{speed}
{
    playerSprite.setRadius(40.f);
    playerSprite.setFillColor(sf::Color::Red);
}

void Player::update()
{
    move(nextMovement);
}

void Player::move(sf::Vector2f movement)
{
    playerSprite.move(movement);
}

void Player::handleDirectionalInput(sf::Keyboard::Key key, bool keyState)
{
    nextMovement.x = 0.0f;
    nextMovement.y = 0.0f;
    switch (key)
    {
    case sf::Keyboard::W:
        nextMovement.y -= 1.0f * keyState;
        break;
     case sf::Keyboard::S:
        nextMovement.y += 1.0f * keyState;
        break;
     case sf::Keyboard::A:
        nextMovement.x -= 1.0f * keyState;
        break;
     case sf::Keyboard::D:
        nextMovement.x += 1.0f * keyState;
        break;
    default:
        break;
    }

    nextMovement * movementSpeed;
}

sf::Vector2f Player::getPos()
{
    return playerSprite.getPosition();
}

void Player::drawPlayer(sf::RenderWindow &window)
{  
    window.draw(playerSprite);
}