#include "EntityHandler.h"

bool EntityHandler::addEnemy(enemyPtr entity)
{
    enemies.push_back(std::move(entity));
    enemies.back()->setBounds(*bounds);
    enemies.back()->setPlayerLocation(_playerPos);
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

std::list<EntityHandler::enemyPtr>& EntityHandler::getEntities()
{
    return enemies;
}

void EntityHandler::setBounds(sf::FloatRect currBounds)
{
    bounds = std::make_shared<sf::FloatRect>(currBounds);
}

void EntityHandler::update(sf::Time dt)
{
    player->update(dt);
    _playerPos->x = player->getPos().x;
    _playerPos->y = player->getPos().y;
    for (auto enemyIter : enemies)
    {
        enemyIter->update(dt);
        if(enemyIter->checkCollision(player->getHitbox()))
            player->setDead();
        for(auto laserIter : player->getLasers()){
            if(enemyIter->checkCollision(laserIter->getHitbox()))
                enemyIter->setDead();
        }
        for(auto enemyProjectileIter : enemyIter->getProjectiles()){
            if(enemyProjectileIter->checkCollision(player->getHitbox()))
                player->setDead();
        }
    }

    removeDeadEntities();
}

void EntityHandler::removeDeadEntities()
{
    enemies.erase(std::remove_if(enemies.begin(),enemies.end(),
        //check if Entity is dead
        [](enemyPtr ent)
        {
            auto dead = !(ent->getAlive());
            if(dead){
                ent.reset();
            }
            return dead; 
        }
        ), enemies.end());
}

