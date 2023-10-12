#include "doctest.h"
#include "Pirhana.h"

TEST_CASE("Pirhana moves toward player location")
{
    auto dt = 0.1f;
    auto enemy = Pirhana{};
    auto mockPlayerLocation = std::make_shared<sf::Vector2f>(sf::Vector2f(100,100));
    enemy.setPlayerLocation(mockPlayerLocation);
    auto enemyInitialPos = enemy.getObjects()[0]->getPosition();
    enemy.update(sf::Time(sf::seconds(dt)));
    auto enemyFinalPos = enemy.getObjects()[0]->getPosition();
    CHECK(abs(enemyFinalPos.x - mockPlayerLocation->x) < abs(enemyInitialPos.x - mockPlayerLocation->x));
    CHECK(abs(enemyFinalPos.y - mockPlayerLocation->y) < abs(enemyInitialPos.y - mockPlayerLocation->y));
}

TEST_CASE("Pirhana wraps around")
{
    auto dt = 0.1f;
    auto enemyStartPos = sf::Vector2f(99,50);
    auto enemy = Pirhana{};
    auto mockBounds = sf::FloatRect(0,0,100,100);
    enemy.setBounds(mockBounds);
    auto mockPlayerLocation = std::make_shared<sf::Vector2f>(sf::Vector2f(300,300));
    enemy.setPlayerLocation(mockPlayerLocation);
    enemy.update(sf::Time(sf::seconds(dt)));
    auto enemyFinalPos = enemy.getObjects()[0]->getPosition();
     //Check enemy after moving passed the right bound, ends up closer to the left bound
    CHECK(enemyFinalPos.x - mockBounds.left < enemyFinalPos.x - mockBounds.left+mockBounds.width);
}

TEST_CASE("Pirhana cannot go higher than top bounds")
{
    auto dt = 0.1f;
    auto enemyStartPos = sf::Vector2f(50,1);
    auto enemy = Pirhana{};
    auto mockBounds = sf::FloatRect(0,0,100,100);
    enemy.setBounds(mockBounds);
    auto mockPlayerLocation = std::make_shared<sf::Vector2f>(sf::Vector2f(50,-100));
    enemy.setPlayerLocation(mockPlayerLocation);
    enemy.update(sf::Time(sf::seconds(dt)));
    auto enemyFinalPos = enemy.getObjects()[0]->getPosition();
    CHECK(enemyFinalPos.y > mockBounds.top);
}

TEST_CASE("Pirhana cannot go lower than bottom bounds")
{
    auto dt = 0.1f;
    auto enemyStartPos = sf::Vector2f(50,99);
    auto enemy = Pirhana{};
    auto mockBounds = sf::FloatRect(0,0,100,100);
    enemy.setBounds(mockBounds);
    auto mockPlayerLocation = std::make_shared<sf::Vector2f>(sf::Vector2f(50,200));
    enemy.setPlayerLocation(mockPlayerLocation);
    enemy.update(sf::Time(sf::seconds(dt)));
    auto enemyFinalPos = enemy.getObjects()[0]->getPosition();
    CHECK(enemyFinalPos.y < mockBounds.top + mockBounds.height);
}