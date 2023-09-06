#ifndef ENTITY_H
#define ENTITY_H
#include <SFML/Graphics.hpp>

class Entity
{
public:
    virtual void drawEnt(sf::RenderTarget& target, sf::RenderStates states) const = 0;
    virtual void update(sf::Time dt) = 0;
    virtual ~Entity(){};
};
#endif