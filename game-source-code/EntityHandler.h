#ifndef ENTITYHANDLER_H
#define ENTITYHANDLER_H
#include <vector>
#include <memory>
#include "Entity.h"

class EntityHandler : public sf::Drawable
{ 
public:
    typedef std::unique_ptr<Entity> entPtr;
    EntityHandler(){};
    bool addEntity(entPtr entity);
private:
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;
    std::vector<entPtr> entities;
};
#endif