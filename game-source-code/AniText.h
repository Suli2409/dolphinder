#ifndef ANITEXT_H
#define ANITEXT_H
#include <SFML/Graphics.hpp>
#include "Animatable.h"

class AniText : public sf::Text, public Animatable
{
public:
    enum class Align { Centre, Left, Right };
    AniText(){}
    AniText(const std::string& text, sf::Font &font, int size, const sf::Vector2i& position, const sf::Color& color = sf::Color::White, AniText::Align align = AniText::Align::Centre )
    {
        this->setString(text);
        this->setFont(font);
        this->setCharacterSize(size);
        switch (align)
        {
        case AniText::Align::Centre:
            this->setOrigin(this->getLocalBounds().getSize().x / 2, this->getLocalBounds().getSize().y / 2);
            break;
        case AniText::Align::Left:
            //this->setOrigin(0, 0);
            break;
        case AniText::Align::Right:
            this->setOrigin(this->getLocalBounds().getSize().x, this->getLocalBounds().getSize().y / 2);
            break;
        default:
            break;
        }
        this->setPosition(sf::Vector2f(position));
        this->setFillColor(color);
    }
    void wiggle(float wiggleAmount, float speed, sf::Time dt)
    {
        Animatable::wiggle(*this, wiggleAmount, speed, dt);
    }

    void colourLerp(sf::Color color1, sf::Color color2, float speed, sf::Time dt)
    {
        Animatable::colourLerp(*this, color1, color2, speed, dt);
    }
};

#endif