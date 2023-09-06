#include "Enemy.h"

Enemy::Enemy()
{
    enemyTexture.loadFromFile("resources/Enemy.png");
    enemySprite.setTexture(enemyTexture);
    enemySprite.setOrigin(enemyTexture.getSize().x/2,enemyTexture.getSize().y/2);
    enemySprite.setScale(-2.5f,2.5f);
    enemySprite.setPosition(600 + rand() % 400, 350 + rand() % 200);
}

Enemy::Enemy(const Enemy &e)
{
    enemySprite = e.enemySprite;
    enemyTexture.loadFromFile("resources/Enemy.png");
    enemySprite.setTexture(enemyTexture);
}

void Enemy::drawEnt(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(enemySprite, states);
}

sf::Vector2f Enemy::handleMovement(sf::Time dt)
{
    velocity.x += rand() % 3 + (-1);
    velocity.y += rand() % 3 + (-1);

    enemySprite.setRotation(atan2(velocity.y,velocity.x) * 180 / M_PI);
    if(enemySprite.getRotation() > 90 && enemySprite.getRotation() < 270){
        enemySprite.setScale((enemySprite.getScale().x),abs(enemySprite.getScale().y)* -1);
    }else{
        enemySprite.setScale((enemySprite.getScale().x),abs(enemySprite.getScale().y));
    }
    auto movement = velocity * movementSpeed * dt.asSeconds();
    return movement;
}

void Enemy::update(sf::Time dt)
{
    enemySprite.move(handleMovement(dt));
}
