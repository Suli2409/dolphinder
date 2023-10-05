#include "doctest.h"
#include "StateManager.h"
#include "MainMenu.h"
#include "SplashScreen.h"


TEST_CASE("Changing state from empty throws error")
{
    auto stateManager = StateManager::get();
    CHECK(stateManager->currentState == nullptr);
    stateManager->nextState = std::make_shared<SplashScreen>();
    CHECK_THROWS(stateManager->changeState());
}

TEST_CASE("Initial State added correctly")
{
    auto stateManager = StateManager::get();
    CHECK(stateManager->currentState == nullptr);
    stateManager->currentState = std::make_shared<SplashScreen>();
    //Create a SplashScreen object for type comparison
    auto splashscreen = SplashScreen();
    CHECK(typeid(*(stateManager->currentState)) == typeid(splashscreen));
}

TEST_CASE("State changed correctly")
{
    auto stateManager = StateManager::get();
    stateManager->currentState = std::make_shared<SplashScreen>();
    stateManager->nextState = std::make_shared<MainMenu>();
    stateManager->changeState();
    auto mainmenu = MainMenu();
    CHECK(typeid(*(stateManager->currentState)) == typeid(mainmenu));
    CHECK(stateManager->nextState == nullptr);
}
