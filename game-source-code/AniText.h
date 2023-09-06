#ifndef ANITEXT_H
#define ANITEXT_H
#include <SFML/Graphics.hpp>
#include "Animatable.h"

class AniText : public sf::Text, public Animatable
{
public:
    AniText(){}
    AniText(const std::string& text, sf::Font &font, int size, const sf::Vector2i& position, const sf::Color& color = sf::Color::White)
    {
        this->setString(text);
        this->setFont(font);
        this->setCharacterSize(size);
        this->setOrigin(this->getLocalBounds().getSize().x / 2, this->getLocalBounds().getSize().y / 2);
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