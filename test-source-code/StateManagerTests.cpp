#include "doctest.h"
#include "StateManager.h"
#include "MainMenu.h"
#include "SplashScreen.h"


TEST_CASE("Getting empty state throws error")
{
    auto stateManager = StateManager::get();
    CHECK_THROWS(stateManager->getCurrentState()->start());
}

TEST_CASE("Initial State added correctly")
{
    auto stateManager = StateManager::get();
    stateManager->setNextState(std::make_shared<SplashScreen>());
    stateManager->changeState();
    //Create a SplashScreen object for type comparison
    auto splashscreen = SplashScreen();
    CHECK(typeid(*(stateManager->getCurrentState())) == typeid(splashscreen));
}

TEST_CASE("State changed correctly")
{
    auto stateManager = StateManager::get();
    stateManager->setNextState(std::make_shared<MainMenu>());
    stateManager->changeState();
    auto mainmenu = MainMenu();
    CHECK(typeid(*(stateManager->getCurrentState())) == typeid(mainmenu));
}
