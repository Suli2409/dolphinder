#include "AniText.h"

AniText::AniText(const sf::String& text,sf::Font &font, int size, const sf::Vector2i& position)
{
    this->setString(text);
    this->setFont(font);
    this->setCharacterSize(size);
    this->setOrigin(this->getLocalBounds().getSize().x / 2, this->getLocalBounds().getSize().y / 2);
    this->setPosition(sf::Vector2f(position));
}

void AniText::wiggleText(float wiggleAmount, float speed, sf::Time dt)
    {
        auto angle = getRotation();

        speed = isClockwise ? speed : -speed;

        if (angle > wiggleAmount && angle < 180 && isClockwise)
            isClockwise = false;
        else if ((angle - 360) < -wiggleAmount && angle > 180 && !isClockwise)
            isClockwise = true;

        rotate(speed * dt.asSeconds());
    };