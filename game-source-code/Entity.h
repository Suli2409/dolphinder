#ifndef ENTITY_H
#define ENTITY_H
#include <SFML/Graphics.hpp>

class Entity : sf::Drawable, sf::Transformable
{
public:
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;
    virtual ~Entity(){};
};
#endif