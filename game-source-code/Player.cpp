#include "Player.h"
#include <math.h>

Player::Player() : movementSpeed{1.0f}{}

Player::Player(float speed) : movementSpeed{speed}
{
    playerSprite.setRadius(40.f);
    playerSprite.setFillColor(sf::Color::Red);
}

void Player::update()
{
    move(handleMovement());
}

void Player::move(const sf::Vector2f &movement)
{
    playerSprite.move(movement);
}

sf::Vector2f Player::handleMovement()
{
    sf::Vector2f movement(0.f, 0.f);
    if (movingUp)
        movement.y -= 1.f;
    if (movingDown)
        movement.y += 1.f;
    if (movingRight)
        movement.x += 1.f;
    if (movingLeft)
        movement.x -= 1.f;

    if((movingUp || movingDown) && (movingRight || movingLeft)){
        movement *= 1.0f / static_cast<float>(sqrt(2));
    }

    movement *= movementSpeed;
    return movement;
}

void Player::handleDirectionalInput(sf::Keyboard::Key key, bool keyState)
{
    switch (key)
    {
    case sf::Keyboard::W:
        movingUp = keyState;
        break;
     case sf::Keyboard::A:
        movingLeft = keyState;
        break;
     case sf::Keyboard::S:
        movingDown = keyState;
        break;
     case sf::Keyboard::D:
        movingRight = keyState;
        break;
    default:
        break;
    }
}

sf::Vector2f Player::getPos()
{
    return playerSprite.getPosition();
}

void Player::drawPlayer(sf::RenderWindow &window)
{  
    window.draw(playerSprite);
}