#ifndef ANISPRITE_H
#define ANISPRITE_H
#include <SFML/Graphics.hpp>
#include "Animatable.h"

class AniSprite : public sf::Sprite, public Animatable
{
public:
    AniSprite(){}
    AniSprite(const sf::Texture &texture,const sf::Vector2f& scale, const sf::Vector2f& position, const sf::Color& color){
    this->setTexture(texture);
    this->setScale(scale);
    this->setOrigin(this->getLocalBounds().getSize().x / 2, this->getLocalBounds().getSize().y / 2);
    this->setPosition(position);
    this->setColor(color);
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