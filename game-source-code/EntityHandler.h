#ifndef ENTITYHANDLER_H
#define ENTITYHANDLER_H
#include <vector>
#include <memory>
#include "Entity.h"
#include "Player.h"

class EntityHandler : public sf::Drawable
{ 
public:
    typedef std::unique_ptr<Entity> entPtr;
    EntityHandler(){};
    bool addEntity(entPtr entity);
    bool addPlayer(Player& currPlayer);
    void update(sf::Time dt = sf::seconds(1.0f));
    void setBounds(sf::FloatRect& currBounds);
private:
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;
    std::vector<entPtr> entities;
    sf::FloatRect* bounds = nullptr;
    Player* player = nullptr;
};
#endif