#include "doctest.h"
#include "StateManager.h"
#include "MainMenu.h"
#include "SplashScreen.h"


TEST_CASE("Changing state from empty throws error")
{
    auto stateManager = StateManager::get();
    CHECK(stateManager->currentState == nullptr);
    stateManager->nextState = new SplashScreen();
    CHECK_THROWS(stateManager->changeState());
}

TEST_CASE("Initial State added correctly")
{
    auto stateManager = StateManager::get();
    CHECK(stateManager->currentState == nullptr);
    stateManager->currentState = new SplashScreen();
    //Create a SplashScreen object for type comparison
    auto splashscreen = SplashScreen();
    CHECK(typeid(*(stateManager->currentState)) == typeid(splashscreen));
}

TEST_CASE("State changed correctly")
{
    auto stateManager = StateManager::get();
    stateManager->currentState = new SplashScreen();
    stateManager->nextState = new MainMenu();
    stateManager->changeState();
    auto mainmenu = MainMenu();
    CHECK(typeid(*(stateManager->currentState)) == typeid(mainmenu));
    CHECK(stateManager->nextState == nullptr);
}
