#include "Enemy.h"

Enemy::Enemy()
{
    enemyTexture.loadFromFile("resources/Enemy.png");
    enemySprite.setTexture(enemyTexture);
}

void Enemy::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(enemySprite, states);
}
