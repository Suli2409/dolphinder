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


TEST_CASE("Testing the player's cardinal movement per keyboard input")
{
    auto player = Player{}; //Make Player object with a movement speed of 1 and a position at origin 0,0
    player.handleDirectionalInput(sf::Keyboard::W,true);
    player.update();
    player.handleDirectionalInput(sf::Keyboard::W,false);
    CHECK(player.getPos().x == 0.f); //confirm no horizontal movement
    CHECK(player.getPos().y == -1.f); //test vertical movement and direction

    player.handleDirectionalInput(sf::Keyboard::S,true);
    player.update();
    player.handleDirectionalInput(sf::Keyboard::S,false);
    CHECK(player.getPos().x == 0.f);
    CHECK(player.getPos().y == 0.f);

    player.handleDirectionalInput(sf::Keyboard::A,true);
    player.update();
    player.handleDirectionalInput(sf::Keyboard::A,false);
    CHECK(player.getPos().x == -1.f);
    CHECK(player.getPos().y == 0.f);

    player.handleDirectionalInput(sf::Keyboard::D,true);
    player.update();
    player.handleDirectionalInput(sf::Keyboard::D,false);
    CHECK(player.getPos().x == 0.f);
    CHECK(player.getPos().y == 0.f);
}

TEST_CASE("Player movement two opposing keys pressed")
{
    auto player = Player{};
    player.handleDirectionalInput(sf::Keyboard::D,true);
    player.handleDirectionalInput(sf::Keyboard::A,true);
    player.handleDirectionalInput(sf::Keyboard::S,true);
    player.handleDirectionalInput(sf::Keyboard::W,true);
    player.update();
    CHECK(player.getPos().x == 0.f);
    CHECK(player.getPos().y == 0.f);
}

TEST_CASE("Player diagonal movement speed is not same as cardinal")
{
    auto player = Player{};
    player.handleDirectionalInput(sf::Keyboard::S,true);
    player.handleDirectionalInput(sf::Keyboard::D,true);
    player.update();
    CHECK(doctest::Approx(player.getPos().x) == 1.0f / sqrt(2));
    CHECK(doctest::Approx(player.getPos().y) == 1.0f / sqrt(2));
}

TEST_CASE("Player movement scales with speed")
{
    auto player = Player(10.f);
    player.handleDirectionalInput(sf::Keyboard::D,true);
    player.update();
    CHECK(player.getPos().x == 10.f);
    CHECK(player.getPos().y == 0.f);
}

TEST_CASE("Player diagonal movement scales with speed")
{
    auto player = Player(10.f);
    player.handleDirectionalInput(sf::Keyboard::D,true);
    player.handleDirectionalInput(sf::Keyboard::S,true);
    player.update();
    player.handleDirectionalInput(sf::Keyboard::D,false);
    player.handleDirectionalInput(sf::Keyboard::S,false);
    CHECK(doctest::Approx(player.getPos().x) == 10.f / sqrt(2));
    CHECK(doctest::Approx(player.getPos().y) == 10.f / sqrt(2));
}