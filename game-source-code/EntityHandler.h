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
    void update(sf::Time dt = sf::seconds(1.0f));
    void setView(sf::View& currView);
private:
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;
    std::vector<entPtr> entities;
    sf::View* view = nullptr;
};
#endif