#include "doctest.h"
#include "Guppy.h"

TEST_CASE("Guppy moves toward player location")
{
    auto dt = 0.1f;
    auto enemy = Guppy{};
    auto mockPlayerLocation = std::make_shared<sf::Vector2f>(sf::Vector2f(100,100));
    enemy.setPlayerLocation(mockPlayerLocation);
    auto enemyInitialPos = enemy.getObjects()[0]->getPosition();
    enemy.update(sf::Time(sf::seconds(dt)));
    auto enemyFinalPos = enemy.getObjects()[0]->getPosition();
    CHECK(abs(enemyFinalPos.x - mockPlayerLocation->x) < abs(enemyInitialPos.x - mockPlayerLocation->x));
    CHECK(abs(enemyFinalPos.y - mockPlayerLocation->y) < abs(enemyInitialPos.y - mockPlayerLocation->y));
}