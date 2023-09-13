#ifndef ENTITY_H
#define ENTITY_H
#include <SFML/Graphics.hpp>

class Entity
{
public:
    virtual void drawEnt(sf::RenderTarget& target, sf::RenderStates states) const = 0;
    virtual void update(sf::Time dt) = 0;
    void setView(sf::View& currView){ view = &currView; }
    virtual ~Entity(){};
protected:
    sf::Texture entityTexture;
    sf::Sprite entitySprite;
    sf::Vector2f velocity;
    sf::View* view = nullptr;
private:
    virtual void move(const sf::Vector2f &movement) = 0;
};
#endif