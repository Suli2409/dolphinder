#ifndef SPLASHSCREEN_H
#define SPLASHSCREEN_H
#include <SFML/Graphics.hpp>
#include <string>

class SplashScreen
{
public:
    SplashScreen()
    {
        splashTexture.loadFromFile("resources/SplashScreen.png");
        splashScreen.setTexture(splashTexture);
    };
    
    sf::Sprite* getScreen(){ return &splashScreen; };

private:
    sf::Texture splashTexture;
    sf::Sprite splashScreen;
};

#endif
