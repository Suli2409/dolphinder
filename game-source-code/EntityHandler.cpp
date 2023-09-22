#include "EntityHandler.h"

bool EntityHandler::addEntity(entityPtr entity)
{
    entities.push_back(std::move(entity));
    entities.back()->setBounds(*bounds);
    return true;
}

bool EntityHandler::addPlayer(playerPtr currPlayer)
{
    player = std::move(currPlayer);
    player->setBounds(*bounds);
    return true;
}

Player& EntityHandler::getPlayer()
{   
    return *player;
}

std::vector<EntityHandler::entityPtr>& EntityHandler::getEntities()
{
    return entities;
}

void EntityHandler::setBounds(sf::FloatRect& currBounds)
{
    bounds = &currBounds;
}

void EntityHandler::update(sf::Time dt)
{
    player->update(dt);

    for (auto iter = entities.begin(); iter != entities.end(); iter++)
    {
        (*iter)->update(dt);
        if((*iter)->checkCollision(player->getHitbox()))
            player->enemyContact();
        if((*iter)->checkCollision(player->getHitbox()))
            player->enemyContact();
    }
}

