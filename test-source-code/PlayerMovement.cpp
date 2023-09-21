#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include <SFML/Graphics.hpp>
#include "Player.h"

TEST_CASE("Testing the player's cardinal movement per keyboard input")
{
    auto player = Player{}; //Make Player object with a movement speed of 1 and a position at origin 0,0
    player.movePlayer(Player::Direction::Up,true);
    player.update();
    player.movePlayer(Player::Direction::Up,false);
    CHECK(player.getPos().x == 0.f); //confirm no horizontal movement
    CHECK(player.getPos().y == -1.f); //test vertical movement and direction

    player.movePlayer(Player::Direction::Down,true);
    player.update();
    player.movePlayer(Player::Direction::Down,false);
    CHECK(player.getPos().x == 0.f);
    CHECK(player.getPos().y == 0.f);

    player.movePlayer(Player::Direction::Left,true);
    player.update();
    player.movePlayer(Player::Direction::Left,false);
    CHECK(player.getPos().x == -1.f);
    CHECK(player.getPos().y == 0.f);

    player.movePlayer(Player::Direction::Right,true);
    player.update();
    player.movePlayer(Player::Direction::Right,false);
    CHECK(player.getPos().x == 0.f);
    CHECK(player.getPos().y == 0.f);
}

TEST_CASE("Player movement two opposing keys pressed")
{
    auto player = Player{};
    player.movePlayer(Player::Direction::Right,true);
    player.movePlayer(Player::Direction::Left,true);
    player.movePlayer(Player::Direction::Down,true);
    player.movePlayer(Player::Direction::Up,true);
    player.update();
    CHECK(player.getPos().x == 0.f);
    CHECK(player.getPos().y == 0.f);
}

TEST_CASE("Player diagonal movement speed is not same as cardinal")
{
    auto player = Player{};
    player.movePlayer(Player::Direction::Down,true);
    player.movePlayer(Player::Direction::Right,true);
    player.update();
    CHECK(doctest::Approx(player.getPos().x) == 1.0f / sqrt(2));
    CHECK(doctest::Approx(player.getPos().y) == 1.0f / sqrt(2));
}

TEST_CASE("Player movement scales with speed")
{
    auto player = Player(10.f);
    player.movePlayer(Player::Direction::Right,true);
    player.update();
    CHECK(player.getPos().x == 10.f);
    CHECK(player.getPos().y == 0.f);
}

TEST_CASE("Player diagonal movement scales with speed")
{
    auto player = Player(10.f);
    player.movePlayer(Player::Direction::Right,true);
    player.movePlayer(Player::Direction::Down,true);
    player.update();
    player.movePlayer(Player::Direction::Right,false);
    player.movePlayer(Player::Direction::Down,false);
    CHECK(doctest::Approx(player.getPos().x) == 10.f / sqrt(2));
    CHECK(doctest::Approx(player.getPos().y) == 10.f / sqrt(2));
}

//TODO: Boundary Collision testing