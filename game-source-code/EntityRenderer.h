#ifndef ENTITYRENDERER_H
#define ENTITYRENDERER_H
#include <SFML/Graphics.hpp>
#include <map>
#include <iostream>
#include "EntityHandler.h"
#include "GameObject.h"

class EntityRenderer
{ 
public:
    EntityRenderer() 
    { 
        loadTextures();
        playerSprite.setTexture(_textures[GameObject::Type::Dolphin]);
        playerSprite.setScale(sf::Vector2f(2.f,2.f));
    }
    void drawObjects(EntityHandler& entityHandler, sf::RenderWindow& window)
    {
        playerSprite.setOrigin(playerSprite.getTexture()->getSize().x/2.f,playerSprite.getTexture()->getSize().y/2.f);
        playerSprite.setPosition(entityHandler.getPlayer().player.getPosition());
        playerSprite.setRotation(entityHandler.getPlayer().player.getRotation());
        playerSprite.setScale(entityHandler.getPlayer().player.getScale());
        window.draw(playerSprite);
    }
    sf::Sprite playerSprite;
private:
    void loadTextures()
    {
        _textures[GameObject::Type::Dolphin].loadFromFile("resources/DolphinIdle.png");
        _textures[GameObject::Type::Gun].loadFromFile("resources/Gun.png");
        _textures[GameObject::Type::Pirhana].loadFromFile("resources/Enemy.png");
    }
    std::map<GameObject::Type,sf::Texture> _textures;
//     virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;
};
#endif