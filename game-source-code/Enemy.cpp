#include "Enemy.h"

Enemy::Enemy()
{
    enemyTexture.loadFromFile("resources/SplashScreen.png");
    enemySprite.setTexture(enemyTexture);
}

void Enemy::drawEnt(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(enemySprite, states);
}
