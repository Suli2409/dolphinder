#ifndef ENTITYRENDERER_H
#define ENTITYRENDERER_H
#include <SFML/Graphics.hpp>
#include <map>
#include <iostream>
#include "EntityHandler.h"
#include "Entity.h"
#include "GameObject.h"

class EntityRenderer
{ 
public:
    EntityRenderer();
    void drawEntities(EntityHandler& entityHandler, sf::RenderWindow& window);
private:
    sf::Sprite spriteFromObject(Entity::gameObjPtr& gameObject);
    void loadTextures();
    std::map<GameObject::Type,sf::Texture> _textures;
};
#endif