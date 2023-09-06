#ifndef ANITEXT_H
#define ANITEXT_H
#include <SFML/Graphics.hpp>

class AniText : public sf::Text
{
public:
    AniText(){}
    AniText(const sf::String& text, sf::Font &font, int size, const sf::Vector2i& position);
    void wiggleText(float wiggleAmount, float speed, sf::Time dt);

private:
    bool isClockwise = true;
    bool isUp = true;
};

#endif