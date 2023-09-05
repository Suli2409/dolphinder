#include "Enemy.h"

Enemy::Enemy()
{
    enemyTexture.loadFromFile("resources/Enemy.png");
    enemySprite.setTexture(enemyTexture);
    enemySprite.setPosition(800,450);
}

void Enemy::drawEnt(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(enemySprite, states);
}
