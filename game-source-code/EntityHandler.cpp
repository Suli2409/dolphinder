#include "EntityHandler.h"
//TODO: return catching for addEntites, generalised method for adding any entity
EntityHandler::EntityHandler()
{
    _randomNumGen = std::mt19937(_seed());
    _distEnem = std::uniform_int_distribution<int>(0, 100);
    _distX = std::uniform_int_distribution<int>(_bounds->left,_bounds->left+_bounds->width);
    _distY = std::uniform_int_distribution<int>(_bounds->top,_bounds->top+_bounds->height);
    srand(_seed());
    addPlayer(std::make_shared<Player>(Player(_playerSpeed, _playerDamping, _playerSize, _verticalSpeedRatio, sf::Vector2f(0,0))));
   
}

bool EntityHandler::addEnemy(enemyPtr entity)
{
    _enemies.push_back(std::move(entity));
    _enemies.back()->setBounds(*_bounds);
    _enemies.back()->setPlayerLocation(_playerPos);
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

bool EntityHandler::addHumanoid(humanoidPtr humanoid)
{
    _humanoids.push_back(std::move(humanoid));
    _humanoids.back()->setBounds(*_bounds);
    return true;
}

void EntityHandler::updatePlayer(sf::Time dt)
{ 
    player->update(dt);
    _playerPos->x = player->getPos().x;
    _playerPos->y = player->getPos().y;
}

void EntityHandler::updateEnemies(sf::Time dt)
{
    for (auto enemyIter : _enemies)
    {
        enemyIter->update(dt);
        if (enemyIter->checkCollision(player->getHitbox()))
            player->killEntity();
        for (auto laserIter : player->getLasers())
        {
            if (enemyIter->checkCollision(laserIter->getHitbox()))
            {
                enemyIter->killEntity();
                laserIter->killEntity();
                _enemyCount[enemyIter->getEnemyType()]--;
                _score += _enemyScore.at(enemyIter->getEnemyType());
            }
        }
        for (auto enemyChildIter : enemyIter->getChildren())
        {
            if (enemyChildIter->checkCollision(player->getHitbox()))
                player->killEntity();
            if (enemyIter->getEnemyType() == Enemy::EnemyType::Grouper)
            {
                for (auto laserIter : player->getLasers())
                {
                    if (enemyChildIter->checkCollision(laserIter->getHitbox()))
                    {
                        enemyChildIter->killEntity();
                    }
                }
            }
        }
    }
}

void EntityHandler::updateOxygen(sf::Time dt)
{
    for (auto oxyIter : _oxygens)
    {
        oxyIter->update(dt);
        if (oxyIter->checkCollision(player->getHitbox()))
        {
            player->refillOxygen();
            _oxygenCount--;
            oxyIter->killEntity();
        }
    }
}

void EntityHandler::updateHumanoids(sf::Time dt)
{
    for (auto humanoidIter : _humanoids)
    {
        humanoidIter->update(dt);
        for (auto laserIter : player->getLasers())
        {
            if (humanoidIter->checkCollision(laserIter->getHitbox()))
            {
                if (humanoidIter->_status == Diver::Status::Captured)
                {
                    humanoidIter->getCaptor()->setStatusNeutral();
                }
                humanoidIter->killEntity();
                laserIter->killEntity();
                _score += _humanoidKillScore;
                _humanoidCount--;
            }
        }
    }
}

Player& EntityHandler::getPlayer()
{   
    return *player;
}

std::list<EntityHandler::entityPtr>& EntityHandler::getEntities()
{
    _allEntities.clear();
    _allEntities.push_back(player);
    _allEntities.insert(_allEntities.end(), _enemies.begin(), _enemies.end());
    _allEntities.insert(_allEntities.end(), _oxygens.begin(), _oxygens.end());
    _allEntities.insert(_allEntities.end(), _humanoids.begin(), _humanoids.end());
    return _allEntities;
}

void EntityHandler::setBounds(sf::FloatRect bounds)
{
    _bounds = std::make_shared<sf::FloatRect>(bounds);
}

void EntityHandler::update(sf::Time dt)
{
    updatePlayer(dt);
    updateEnemies(dt);
    updateOxygen(dt);
    updateHumanoids(dt);

    runSpawnCycle();
    spawnOxygen();
    spawnHumanoid();
    if(_humanoidAbductionTimer.getElapsedTime() >= _humanoidAbductionCooldown){
        runAbductionCycle();
    }
    removeDeadEntities();
}

void EntityHandler::removeDeadEntities()
{
    _enemies.erase(std::remove_if(_enemies.begin(),_enemies.end(),
        //check if Entity is dead
        [](enemyPtr ent)
        {
            auto dead = !(ent->getAlive());
            if(dead){
                ent.reset();
            }
            return dead; 
        }
        ), _enemies.end());

    _pirhanaList.erase(std::remove_if(_pirhanaList.begin(),_pirhanaList.end(),
        //check if Entity is dead
        [](enemyPtr ent)
        {
            auto dead = !(ent->getAlive());
            if(dead){
                ent.reset();
            }
            return dead; 
        }
    ), _pirhanaList.end());

    _oxygens.erase(std::remove_if(_oxygens.begin(),_oxygens.end(),
        //check if Entity is dead
        [](oxygenPtr ent)
        {
            auto dead = !(ent->getAlive());
            if(dead){
                ent.reset();
            }
            return dead; 
        }
        ), _oxygens.end());

    _humanoids.erase(std::remove_if(_humanoids.begin(),_humanoids.end(),
        //check if Entity is dead
        [](humanoidPtr ent)
        {
            auto dead = !(ent->getAlive());
            if(dead){
                ent.reset();
            }
            return dead; 
        }
        ), _humanoids.end());
}

bool EntityHandler::spawnEnemyOfType(Enemy::EnemyType type)
{
    if(_enemyCount[type] < _maxEnemyOfType.at(type) && _cooldownTimer.getElapsedTime() > _spawnCooldown && _totalEnemiesSpawned < _totalEnemies){
        addEnemy(enemyFactory(type));
        _enemyCount[type]++;
        _totalEnemiesSpawned++;
        _cooldownTimer.restart();
        return true;
    }
    return false;
}

void EntityHandler::spawnOxygen()
{
    if(_oxygenCount < _maxOxygen && _oxygenSpawnTimer.getElapsedTime() > _oxygenSpawnCooldown){
        addOxygen(std::make_unique<Oxygen>(Oxygen(getRandomPosition().x, *_bounds)));
        _oxygenCount++;
        _oxygenSpawnTimer.restart();
    }
}

void EntityHandler::spawnHumanoid()
{
    if(_humanoidCount < _maxHumanoids){
        addHumanoid(std::make_unique<Diver>(Diver(sf::Vector2f(getRandomPosition().x, _bounds->height/2.f))));
        _humanoidCount++;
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

bool EntityHandler::checkEnemiesDepleted()
{
    auto allTypesDead = true;

    for(auto iter : _enemyCount)
    {
        if(iter.second != 0)
        {
            allTypesDead = false;
            break;
        } else { continue; }
    }

    return (_totalEnemiesSpawned >= _totalEnemies && allTypesDead);
}

EntityHandler::enemyPtr EntityHandler::enemyFactory(Enemy::EnemyType type)
{
    enemyPtr enemy;
    switch (type)
    {
    case Enemy::EnemyType::Pirhana:
        {
        auto pirhana = std::make_shared<Pirhana>(Pirhana(getRandomPosition()));
        enemy = pirhana;
        _pirhanaList.push_back(pirhana);
        break;
        }
    case Enemy::EnemyType::Grouper:
        enemy = std::make_shared<Grouper>(Grouper(getRandomPosition()));
        break; 
    case Enemy::EnemyType::Bomber:
        enemy = std::make_shared<Bomber>(Bomber(getRandomPosition(), player));
        break; 
    default:
        {
        throw std::runtime_error("Invalid/Unspawnable Enemy Type ... Spawning Pirhana");;
        auto pirhana = std::make_shared<Pirhana>(Pirhana(getRandomPosition()));
        enemy = pirhana;
        _pirhanaList.push_back(pirhana);
        break;
        }
    }
    return enemy;
}

void EntityHandler::runSpawnCycle()
{
    auto enemChance = _distEnem(_randomNumGen);
    auto type = Enemy::EnemyType::Pirhana;

    if(enemChance < 40)
    {
        type = Enemy::EnemyType::Bomber;
    }

    if(enemChance < 20)
    {
        type = Enemy::EnemyType::Grouper;
    }

    if(!spawnEnemyOfType(type)){
        spawnEnemyOfType(Enemy::EnemyType::Pirhana);
    }
}

void EntityHandler::runAbductionCycle()
{
    if(_humanoids.size() <= 0){
            return;
    }

    if(_humanoids.front()->confirmLanded()){
            _humanoidAbductionTimer.restart();
            _pirhanaList.front()->setStatusNeutral();
            _score += _humanoidSaveScore;
            return;
    }

    if(_pirhanaList.size() > 0)
    {
        if(_pirhanaList.front()->getStatus() == Pirhana::Status::Mutated){
            std::swap(_pirhanaList.back(),_pirhanaList.front());
            if(_pirhanaList.front()->getStatus() == Pirhana::Status::Mutated){
                return;
            }
        }

        if(_pirhanaList.front()->captureTarget(std::make_shared<sf::Vector2f>(_humanoids.front()->getHitbox().getPosition()))){
            _humanoids.front()->_status = Diver::Status::Captured;
            _humanoids.front()->getCaptor() = _pirhanaList.front();
            _humanoids.front()->getSavior() = player;
        }
    }
}

int EntityHandler::getScore() const
{
    return _score;
}