#include <SFML/Graphics.hpp>

int main()
{   
    auto window = sf::RenderWindow(sf::VideoMode(1600, 900), "Defender", sf::Style::Titlebar | sf::Style::Close);

    while (window.isOpen())
    {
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