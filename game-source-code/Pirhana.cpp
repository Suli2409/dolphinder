#include "Pirhana.h"

Pirhana::Pirhana(sf::Vector2f position)
{   

}

sf::Vector2f Pirhana::handleMovement(sf::Time dt)
{   
    auto movement = _velocity * movementSpeed * dt.asSeconds();
    return movement;
}

void Pirhana::alignEnemy()
{

}

void Pirhana::update(sf::Time dt)
{

}

void Pirhana::fireMissile()
{   

}

void Pirhana::move(const sf::Vector2f &movement)
{

}