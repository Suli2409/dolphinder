#include "EntityRenderer.h"

EntityRenderer::EntityRenderer()
{
    loadTextures();
}

void EntityRenderer::drawEntities(EntityHandler& entityHandler, sf::RenderTarget& window)
{
    for(auto iter : entityHandler.getEntities())
    {
        for(auto iter2 : iter->getObjects())
        {
            window.draw(spriteFromObject(iter2));
        }
    }
    for(auto iter : entityHandler.getPlayer().getObjects()){
        window.draw(spriteFromObject(iter));
    }
}

sf::Sprite EntityRenderer::spriteFromObject(Entity::gameObjPtr& gameObject)
{
    auto sprite = sf::Sprite{};
    sprite.setTexture(_textures[gameObject->getType()]);
    sprite.setOrigin(sprite.getTexture()->getSize().x/2.f,sprite.getTexture()->getSize().y/2.f);
    sprite.setPosition(gameObject->getPosition());
    sprite.setRotation(gameObject->getRotation());
    sprite.setScale(gameObject->getScale());
    return sprite;
}

void EntityRenderer::loadTextures()
{
    _textures[GameObject::Type::Dolphin].loadFromFile("resources/DolphinIdle.png");
    _textures[GameObject::Type::Gun].loadFromFile("resources/Gun.png");
    _textures[GameObject::Type::Pirhana].loadFromFile("resources/Enemy.png");
    _textures[GameObject::Type::Laser].loadFromFile("resources/Laser.png");
    _textures[GameObject::Type::Missile].loadFromFile("resources/Missile.png");
    _textures[GameObject::Type::Shield].loadFromFile("resources/Bubble.png");
}