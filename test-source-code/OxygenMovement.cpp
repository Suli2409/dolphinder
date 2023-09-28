#include "doctest.h"
#include "Oxygen.h"

TEST_CASE("Oxygen does not have any horizontal displacement")
{
    auto dt = 0.1f;
    auto oxygenPos = sf::Vector2f(50,50);
    auto mockBounds = sf::FloatRect(0,0,100,100);
    auto oxygen = Oxygen{oxygenPos.x, mockBounds};
    oxygen.update(sf::Time(sf::seconds(dt)));
    auto oxygenFinalPos = oxygen.getObjects()[0]->getPosition();
    CHECK(oxygenFinalPos.x == oxygenPos.x);
}
