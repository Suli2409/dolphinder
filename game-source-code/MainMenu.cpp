#include "MainMenu.h"

bool MainMenu::start()
{
    splashTexture.loadFromFile("resources/SplashScreen.png");
    splashSprite.setTexture(splashTexture);
    splashSprite.setColor(sf::Color::Red);
    return true;
}

void MainMenu::handleEvents(sf::Event &event)
{
    switch (event.type)
    {
    default:
        break;
    }
}

void MainMenu::handleInputs(sf::Keyboard::Key key, bool state)
{
    switch (key)
    {
    default:
        if (!state){sm->setNextState(SplashScreen::get());}
        break;
    }
}

void MainMenu::render(sf::RenderWindow &window)
{
    window.draw(splashSprite);
}

MainMenu MainMenu::splashScreen;
MainMenu::MainMenu() {}