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
    }
    void drawObjects(EntityHandler& entityHandler, sf::RenderWindow& window)
    {
        auto entitySprites = std::vector<sf::Sprite>();
        for(auto iter : entityHandler.getEntities())
        {
            for(auto iter2 : iter->getObjects())
            {
                entitySprites.push_back(sf::Sprite());
                entitySprites.back().setTexture(_textures[iter2->getType()]);
                entitySprites.back().setOrigin(entitySprites.back().getTexture()->getSize().x/2.f,entitySprites.back().getTexture()->getSize().y/2.f);
                entitySprites.back().setPosition(iter2->getPosition());
                entitySprites.back().setRotation(iter2->getRotation());
                entitySprites.back().setScale(iter2->getScale());
                window.draw(entitySprites.back());
            }
        }
        for(auto iter : entityHandler.getPlayer().getObjects()){
            entitySprites.push_back(sf::Sprite());
            entitySprites.back().setTexture(_textures[iter->getType()]);
            entitySprites.back().setOrigin(entitySprites.back().getTexture()->getSize().x/2.f,entitySprites.back().getTexture()->getSize().y/2.f);
            entitySprites.back().setPosition(iter->getPosition());
            entitySprites.back().setRotation(iter->getRotation());
            entitySprites.back().setScale(iter->getScale());
            window.draw(entitySprites.back());
        }
    }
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