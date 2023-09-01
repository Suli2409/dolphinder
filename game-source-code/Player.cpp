#include "Player.h"

Player::Player()
{
    playerSprite.setRadius(40.f);
    playerSprite.setFillColor(sf::Color::Red);
}


void Player::move(sf::Vector2f movement)
{
    playerSprite.move(movement);
}

sf::Vector2f Player::getPos()
{
    return playerSprite.getPosition();
}

void Player::drawPlayer(sf::RenderWindow &window)
{  
    window.draw(playerSprite);
}