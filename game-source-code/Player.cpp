#include "Player.h"
#include <math.h>

Player::Player(float speed, float damping, float size, float verticalRatio, sf::Vector2f origin) : movementSpeed{speed}, movementDamping{damping}, verticalSpeedRatio{verticalRatio}
{
    playerTexture.loadFromFile("resources/DolphinIdle.png");
    playerSprite.setTexture(playerTexture);
    playerSprite.setOrigin(playerTexture.getSize().x/2,playerTexture.getSize().y/2);
    playerSprite.setScale(size,size);
    playerSprite.setPosition(origin.x/2,origin.y/2);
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
    movementVector *= movementDamping;
    //Clamps velocity when near zero
    movementVector.x *= !(abs(movementVector.x) < 0.01);
    movementVector.y *= !(abs(movementVector.y) < 0.01);

    auto moveFactor = 1.0f;
    if((movingUp || movingDown) && (movingRight || movingLeft)){
        moveFactor = 1.0f / static_cast<float>(sqrt(2));
    }

    if (movingUp)
        movementVector.y -= moveFactor * verticalSpeedRatio;
    if (movingDown)
        movementVector.y += moveFactor * verticalSpeedRatio;
    if (movingRight)
        movementVector.x += moveFactor;
    if (movingLeft)
        movementVector.x -= moveFactor;

    if(movementVector.x >= 0){
        playerSprite.setScale(abs(playerSprite.getScale().x) * -1 ,(playerSprite.getScale().y));
    }else{
        playerSprite.setScale(abs(playerSprite.getScale().x) * 1 ,(playerSprite.getScale().y));
    }

    auto movement = movementVector * movementSpeed * dt.asSeconds();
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