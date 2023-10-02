#include "EntityRenderer.h"

EntityRenderer::EntityRenderer()
{
    loadTextures();
}

void EntityRenderer::drawEntities(EntityHandler& entityHandler, sf::RenderTarget& window, bool isMinimap)
{
    for(auto iter : entityHandler.getEntities())
    {
        for(auto iter2 : iter->getObjects())
        {
            if(!isMinimap){
                window.draw(spriteFromObject(iter2));
            } else {
                window.draw(miniIconFromObject(iter2));
            }
        }
    }
    for(auto iter : entityHandler.getPlayer().getObjects()){
        if(!isMinimap){
            window.draw(spriteFromObject(iter));
        } else {
            window.draw(miniIconFromObject(iter));
        }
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

sf::RectangleShape EntityRenderer::miniIconFromObject(Entity::gameObjPtr& gameObject)
{
    auto dimensions = sf::Vector2f{40.f,20.f};
    auto rect = sf::RectangleShape{dimensions};
    auto scale = 1.f;
    rect.setOrigin(rect.getSize().x/2.f,rect.getSize().y/2.f);
    rect.setPosition(gameObject->getPosition());
    switch (gameObject->getType())
    {
    case GameObject::Type::Dolphin:
        rect.setFillColor(sf::Color::Green);
        break;
    case GameObject::Type::Gun:
        rect.setFillColor(sf::Color::Green);
        scale = 2.f;
        break;
    case GameObject::Type::Shield:
        rect.setFillColor(sf::Color::Transparent);
        break;
    case GameObject::Type::Laser:
        rect.setFillColor(sf::Color::Blue);
        scale = 0.5f;
        break;
    case GameObject::Type::Missile:
        rect.setFillColor(sf::Color::Magenta);
        scale = 0.5f;
        break;
    case GameObject::Type::Oxygen:
        rect.setFillColor(sf::Color::Cyan);
        scale = 2.f;
        break;
    case GameObject::Type::Grouper:
        rect.setFillColor(sf::Color::Yellow);
        scale = 2.f;
        break;
    case GameObject::Type::Guppy:
        rect.setFillColor(sf::Color::Yellow);
        break;
    default:
        rect.setFillColor(sf::Color::Red);
        break;
    }
    scale = gameObject->getScale().x == 0.f ? 0.f : scale;
    rect.scale(scale,scale);
    return rect;
}

void EntityRenderer::loadTextures()
{
    _textures[GameObject::Type::Dolphin].loadFromFile("resources/DolphinIdle.png");
    _textures[GameObject::Type::Gun].loadFromFile("resources/Gun.png");
    _textures[GameObject::Type::Pirhana].loadFromFile("resources/Enemy.png");
    _textures[GameObject::Type::Laser].loadFromFile("resources/Laser.png");
    _textures[GameObject::Type::Missile].loadFromFile("resources/Missile.png");
    _textures[GameObject::Type::Shield].loadFromFile("resources/Bubble.png");
    _textures[GameObject::Type::Oxygen].loadFromFile("resources/Tank.png");
    _textures[GameObject::Type::Grouper].loadFromFile("resources/Grouper.png");
    _textures[GameObject::Type::Guppy].loadFromFile("resources/Guppy.png");
    _textures[GameObject::Type::Bomber].loadFromFile("resources/Guppy.png");
    _textures[GameObject::Type::Bomb].loadFromFile("resources/Bomb.png");
    _textures[GameObject::Type::Diver].loadFromFile("resources/Diver.png");
}