#include <SFML/Graphics.hpp>
#include <string>

int main()
{   
    auto window = sf::RenderWindow(sf::VideoMode(1600, 900), "Defender", sf::Style::Titlebar | sf::Style::Close);
    auto splash = true;
    auto splashScreen = sf::Texture();
    splashScreen.loadFromFile("resources/SplashScreen.png");
    auto splashScreenSprite = sf::Sprite(splashScreen);

    while (window.isOpen())
    {
        while(splash)
        {   
            window.draw(splashScreenSprite);
            window.display();
            sf::Event event;
            while (window.pollEvent(event))
            {
                switch (event.type)
                {
                case sf::Event::KeyReleased:
                    if(event.key.code == sf::Keyboard::Escape){ window.close(); }
                    splash = false;
                    break;
                case sf::Event::Closed:
                    window.close();
                    break;
                }
            }
        }
 
        sf::Event event;
        while (window.pollEvent(event))
        {
            switch (event.type)
            {
            case sf::Event::KeyReleased:
                if(event.key.code == sf::Keyboard::Escape){ window.close(); }
                break;
            case sf::Event::Closed:
                window.close();
                break;
            }
        }
        window.clear();
        window.display();
    }
}