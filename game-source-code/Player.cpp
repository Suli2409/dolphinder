#include "Player.h"
#include <math.h>

Player::Player() : movementSpeed{1.0f}{}

Player::Player(float speed) : movementSpeed{speed}
{
    playerSprite.setRadius(20.f);
    playerSprite.setFillColor(sf::Color::Red);
}

Player::Player(float speed, sf::Vector2f origin) : movementSpeed{speed}
{
    auto size = 20.0f;
    playerSprite.setRadius(size);
    playerSprite.setPosition(origin.x-size/2,origin.y-size/2);
    playerSprite.setFillColor(sf::Color::Red);
}

void Player::update(sf::Time dt)
{
    move(handleMovement(dt));
}

void Player::move(const sf::Vector2f &movement)
{
    playerSprite.move(movement);
}

sf::Vector2f Player::handleMovement(sf::Time dt)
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

    movement *= (movementSpeed * dt.asSeconds());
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