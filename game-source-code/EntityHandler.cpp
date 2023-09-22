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

std::list<EntityHandler::entityPtr>& EntityHandler::getEntities()
{
    return entities;
}

void EntityHandler::setBounds(sf::FloatRect currBounds)
{
    bounds = std::make_shared<sf::FloatRect>(currBounds);
}

void EntityHandler::update(sf::Time dt)
{
    player->update(dt);

    for (auto entityIter : entities)
    {
        entityIter->update(dt);
        if(entityIter->checkCollision(player->getHitbox()))
            player->setDead();
        for(auto laserIter : player->getLasers()){
            if(entityIter->checkCollision(laserIter->getHitbox()))
                entityIter->setDead();
        }
    }

    removeDeadEntities();
}

void EntityHandler::removeDeadEntities()
{
    entities.erase(std::remove_if(entities.begin(),entities.end(),
        //check if Entity is dead
        [](entityPtr ent)
        {
            auto dead = !(ent->getAlive());
            if(dead){
                ent.reset();
            }
            return dead; 
        }
        ), entities.end());
}

