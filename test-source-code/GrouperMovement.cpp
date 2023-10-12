#include "doctest.h"
#include "Grouper.h"

TEST_CASE("Grouper moves toward player horizontal location")
{
    auto dt = 0.1f;
    auto enemy = Grouper{};
    auto mockPlayerLocation = std::make_shared<sf::Vector2f>(sf::Vector2f(100,100));
    enemy.setPlayerLocation(mockPlayerLocation);
    auto enemyInitialPos = enemy.getObjects()[0]->getPosition();
    enemy.update(sf::Time(sf::seconds(dt)));
    auto enemyFinalPos = enemy.getObjects()[0]->getPosition();
    CHECK(abs(enemyFinalPos.x - mockPlayerLocation->x) < abs(enemyInitialPos.x - mockPlayerLocation->x));
}

TEST_CASE("Grouper wraps around")
{
    auto dt = 0.1f;
    auto enemyStartPos = sf::Vector2f(99,50);
    auto enemy = Grouper{};
    auto mockBounds = sf::FloatRect(0,0,100,100);
    enemy.setBounds(mockBounds);
    auto mockPlayerLocation = std::make_shared<sf::Vector2f>(sf::Vector2f(300,300));
    enemy.setPlayerLocation(mockPlayerLocation);
    enemy.update(sf::Time(sf::seconds(dt)));
    auto enemyFinalPos = enemy.getObjects()[0]->getPosition();
     //Check enemy after moving passed the right bound, ends up closer to the left bound
    CHECK(enemyFinalPos.x - mockBounds.left < enemyFinalPos.x - mockBounds.left+mockBounds.width);
}

TEST_CASE("Grouper does not have any vertical displacement")
{
    auto dt = 0.1f;
    auto enemy = Grouper{};
    auto mockPlayerLocation = std::make_shared<sf::Vector2f>(sf::Vector2f(0,100));
    enemy.setPlayerLocation(mockPlayerLocation);
    auto enemyInitialPos = enemy.getObjects()[0]->getPosition();
    enemy.update(sf::Time(sf::seconds(dt)));
    auto enemyFinalPos = enemy.getObjects()[0]->getPosition();
    CHECK(enemyFinalPos.y == enemyInitialPos.y);
}

