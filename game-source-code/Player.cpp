#include "Player.h"

Player::Player()
{
    playerSprite.setRadius(40.f);
    playerSprite.setFillColor(sf::Color::Red);
}

void Player::drawPlayer(sf::RenderWindow &window)
{  
    window.draw(playerSprite);
}