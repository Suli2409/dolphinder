#include "doctest.h"
#include "Diver.h"
#include "Pirhana.h"
#include "Player.h"
#include <memory>

//This tests the Humanoid Abduction Sequence

TEST_CASE("Pirhana moves towards Diver")
{
    auto pirhana = std::make_shared<Pirhana>(sf::Vector2f(100,100));
    auto diver = std::make_shared<Diver>();
    auto diverPos = diver->getObjects()[0]->getPosition();
    auto dt = sf::Time(sf::seconds(10.f));
    pirhana->captureTarget(std::make_shared<sf::Vector2f>(diverPos));
    auto initialPos = pirhana->getObjects()[0]->getPosition();
    pirhana->update(dt);
    auto finalPos = pirhana->getObjects()[0]->getPosition();
    CHECK(initialPos.x > finalPos.x);
    CHECK(initialPos.y > finalPos.y);
}

TEST_CASE("Diver matches Pirhana position after Captured")
{
    auto pirhana = std::make_shared<Pirhana>();
    auto diver = std::make_shared<Diver>(sf::Vector2f(100,100));
    auto diverPos = diver->getObjects()[0]->getPosition();
    auto dt = sf::Time(sf::seconds(10.f));

    diver->_status = Diver::Status::Captured;
    diver->getCaptor() = pirhana;
    diver->getSavior() = std::make_shared<Player>(1.f,0.f,2.f,1.f,sf::Vector2f(1000,1000)); //Player far away

    diver->update(dt);
    auto diverFinalPos = diver->getObjects()[0]->getPosition();
    auto pirhanaPosition = diver->getObjects()[0]->getPosition();
    CHECK(doctest::Approx(diverFinalPos.x) == pirhanaPosition.x);
    CHECK(doctest::Approx(diverFinalPos.y) == pirhanaPosition.y);
}

TEST_CASE("Diver Falls vertically after Pirhana is killed")
{
    auto diver = std::make_shared<Diver>(sf::Vector2f(100,100));
    auto diverPos = diver->getObjects()[0]->getPosition();
    auto dt = sf::Time(sf::seconds(10.f));

    diver->_status = Diver::Status::Falling;
    diver->getCaptor() = nullptr; //Simulate killed Pirhana
    diver->getSavior() = std::make_shared<Player>(1.f,0.f,2.f,1.f,sf::Vector2f(1000,1000)); //Player far a way
    diver->update(dt);
    auto diverFinalPos = diver->getObjects()[0]->getPosition();
    CHECK(diverFinalPos.y > diverPos.y);
    CHECK(diverFinalPos.x == diverPos.x);
}