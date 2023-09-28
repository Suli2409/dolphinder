#include "EntityHandler.h"

EntityHandler::EntityHandler()
{
    _randomNumGen = std::mt19937(_seed());
}

bool EntityHandler::addEnemy(enemyPtr entity)
{
    enemies.push_back(std::move(entity));
    enemies.back()->setBounds(*_bounds);
    enemies.back()->setPlayerLocation(_playerPos);
    return true;
}

bool EntityHandler::addPlayer(playerPtr currPlayer)
{
    player = std::move(currPlayer);
    player->setBounds(*_bounds);
    return true;
}

bool EntityHandler::addOxygen(oxygenPtr oxygen)
{
    _oxygens.push_back(std::move(oxygen));
    _oxygens.back()->setBounds(*_bounds);
    return true;
}

Player& EntityHandler::getPlayer()
{   
    return *player;
}

std::list<EntityHandler::entityPtr> EntityHandler::getEntities()
{
    auto entityList = std::list<entityPtr>();
    entityList.insert(entityList.end(), enemies.begin(), enemies.end());
    entityList.insert(entityList.end(), _oxygens.begin(), _oxygens.end());
    return entityList;
}

void EntityHandler::setBounds(sf::FloatRect currBounds)
{
    _bounds = std::make_shared<sf::FloatRect>(currBounds);
    _distX = std::uniform_int_distribution<int>(_bounds->left,_bounds->left+_bounds->width);
    _distY = std::uniform_int_distribution<int>(_bounds->top,_bounds->top+_bounds->height);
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
            player->killEntity();
        for(auto laserIter : player->getLasers()){
            if(enemyIter->checkCollision(laserIter->getHitbox())){
                enemyIter->killEntity();
                _enemyCount--;
            }
        }
        for(auto enemyProjectileIter : enemyIter->getProjectiles()){
            if(enemyProjectileIter->checkCollision(player->getHitbox()))
                player->killEntity();
        }
    }

    for(auto oxyIter : _oxygens)
    {
        oxyIter->update(dt);
        if(oxyIter->checkCollision(player->getHitbox()))
            player->refillOxygen();
    }

    spawnPirhana();
    spawnOxygen();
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

void EntityHandler::spawnPirhana()
{
    if(_enemyCount < _maxPirhanas && _cooldownTimer.getElapsedTime() > _spawnCooldown && _totalEnemiesSpawned < _totalEnemies){
        addEnemy(std::make_unique<Enemy>(Enemy(getRandomPosition())));
        _enemyCount++;
        _totalEnemiesSpawned++;
        _cooldownTimer.restart();
    }
}

void EntityHandler::spawnOxygen()
{
        if(_oxygenCount < _maxOxygen && _oxygenSpawnTimer.getElapsedTime() > _oxygenSpawnCooldown){
        addOxygen(std::make_unique<Oxygen>(Oxygen(getRandomPosition().x, *_bounds)));
        _oxygenCount++;
        _oxygenSpawnTimer.restart();
    }
}

sf::Vector2f EntityHandler::getRandomPosition()
{
    auto position = sf::Vector2f(_distX(_randomNumGen),_distY(_randomNumGen));
    auto playerDistance = position - *(_playerPos);
    if(sqrt(pow(playerDistance.x,2) + pow(playerDistance.y,2)) < _playerSafeRange){
        position.x += playerDistance.x > 0 ? _playerSafeRange : -_playerSafeRange;
    }
    return position;
}

bool EntityHandler::getAllEnemiesDead()
{
    return (_totalEnemiesSpawned >= _totalEnemies && _enemyCount == 0);
}
