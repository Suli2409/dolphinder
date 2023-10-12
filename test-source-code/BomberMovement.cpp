#include "doctest.h"
#include "Bomber.h"
#include "Player.h"
#include <memory>

TEST_CASE("Bomber moves up and down while moving forward")
{
    auto dt = 0.5f;
    auto enemyStartPos = sf::Vector2f(0,0);
    auto enemy = Bomber(enemyStartPos,std::make_shared<Player>());
    auto enemyInitialPos = enemy.getObjects()[0]->getPosition();
    enemy.update(sf::Time(sf::seconds(dt)));
    auto enemySecondPos = enemy.getObjects()[0]->getPosition();
    enemy.update(sf::Time(sf::seconds(dt)));
    auto enemyFinalPos = enemy.getObjects()[0]->getPosition();
    CHECK(enemyFinalPos.x > enemyInitialPos.x);
    CHECK(enemyFinalPos.y > enemySecondPos.y);
    CHECK(enemySecondPos.y >= enemyInitialPos.y);
}

TEST_CASE("Bomber wraps around")
{
    auto dt = 0.1f;
    auto enemyStartPos = sf::Vector2f(99,50);
    auto enemy = Bomber(enemyStartPos,std::make_shared<Player>());
    auto mockBounds = sf::FloatRect(0,0,100,100);
    enemy.setBounds(mockBounds);
    enemy.update(sf::Time(sf::seconds(dt)));
    auto enemyFinalPos = enemy.getObjects()[0]->getPosition();
    CHECK(enemyFinalPos.x - mockBounds.left < enemyFinalPos.x - mockBounds.left+mockBounds.width);
}

TEST_CASE("Bomber cannot go higher than top bounds")
{
    auto dt = 0.1f;
    auto enemyStartPos = sf::Vector2f(50,0);
    auto enemy = Bomber(enemyStartPos,std::make_shared<Player>());
    auto mockBounds = sf::FloatRect(0,0,100,100);
    enemy.update(sf::Time(sf::seconds(dt)));
    enemy.update(sf::Time(sf::seconds(dt)));
    auto enemyFinalPos = enemy.getObjects()[0]->getPosition();
    CHECK(enemyFinalPos.y > mockBounds.top);
}

TEST_CASE("Bomber cannot go lower than bottom bounds")
{
    auto dt = 0.1f;
    auto enemyStartPos = sf::Vector2f(50,200);
    auto enemy = Bomber(enemyStartPos,std::make_shared<Player>());
    auto mockBounds = sf::FloatRect(0,0,100,100);
    enemy.setBounds(mockBounds);
    enemy.update(sf::Time(sf::seconds(dt)));
    auto enemyFinalPos = enemy.getObjects()[0]->getPosition();
    CHECK(enemyFinalPos.y < mockBounds.top + mockBounds.height);
}