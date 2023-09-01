#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include <SFML/Graphics.hpp>
#include "Player.h"

TEST_CASE("Player sprite moves as expected")
{
    Player player;
    player.move(sf::Vector2f(0.f,1.f));
    CHECK(player.getPos().x == 0.f);
    CHECK(player.getPos().y == 1.f);
}