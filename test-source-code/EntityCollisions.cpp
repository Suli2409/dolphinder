#include "doctest.h"
#include <memory>
#include <vector>
#include "Entity.h"
#include "Player.h"
#include "Pirhana.h"

TEST_CASE("Colliding entities return collision")
{
    //Instantiate (0,0) positioned Player
    auto player = Player{};
    //Instantiate (0,0) positioned Enemy
    auto enemy = Pirhana{};
    
    CHECK(player.checkCollision(enemy.getHitbox()));
    CHECK(enemy.checkCollision(player.getHitbox()));
}

TEST_CASE("Non-colliding entities return no collision")
{
    //Instantiate (0,0) positioned Player
    auto player = Player{};
    auto enemyPosition = sf::Vector2f(100,100);
    auto enemy = Pirhana{enemyPosition};
    
    CHECK_FALSE(player.checkCollision(enemy.getHitbox()));
    CHECK_FALSE(enemy.checkCollision(player.getHitbox()));
}

TEST_CASE("Collisions interface independant of entity type")
{
    std::vector<std::shared_ptr<Entity>> entities;
    //Instantiate (0,0) positioned entities
    entities.push_back(std::make_shared<Player>(Player{}));
    entities.push_back(std::make_shared<Pirhana>(Pirhana{}));
    
    CHECK(entities[0]->checkCollision(entities[1]->getHitbox()));
    CHECK(entities[1]->checkCollision(entities[0]->getHitbox()));
}

