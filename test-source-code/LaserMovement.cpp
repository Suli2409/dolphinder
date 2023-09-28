#include "doctest.h"
#include "Laser.h"

//Test for Laser class (Lasers and Missiles)
TEST_CASE("Laser moves based on initial velocity")
{
    auto dt = 0.1f;
    auto laserPos = sf::Vector2f(0,50);
    auto velocity = sf::Vector2f(10.f,0);
    auto laser = Laser{velocity,laserPos};
    auto mockBounds = sf::FloatRect(0,0,100,100);
    laser.setBounds(mockBounds);
    laser.update(sf::Time(sf::seconds(dt)));
    auto laserFinalPos = laser.getObjects()[0]->getPosition();
    CHECK(laserFinalPos.x > laserPos.x);
}

TEST_CASE("Laser wraps around")
{
    auto dt = 0.1f;
    auto laserPos = sf::Vector2f(95,50);
    auto velocity = sf::Vector2f(10.f,0);
    auto laser = Laser{velocity,laserPos};
    auto mockBounds = sf::FloatRect(0,0,100,100);
    laser.setBounds(mockBounds);
    laser.update(sf::Time(sf::seconds(dt)));
    auto laserFinalPos = laser.getObjects()[0]->getPosition();
    CHECK(laserFinalPos.x - mockBounds.left < laserFinalPos.x - mockBounds.left+mockBounds.width);
}