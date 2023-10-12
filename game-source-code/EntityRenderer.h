#ifndef ENTITYRENDERER_H
#define ENTITYRENDERER_H
#include <SFML/Graphics.hpp>
#include <list>
#include <memory>
#include "Entity.h"
#include "GameObject.h"
#include "TextureLoader.h"

class EntityRenderer
{ 
public:
    EntityRenderer();
    /// @brief Draws sprite representations a list of Entity Objects to a sf::RenderTarget
    /// @details Draws all Entity Objects by generating a sprite based on the GameObject Types contained within the Entity
    /// @param entities A list of shared pointers to the Base class Entity
    /// @param window The render target onto which to draw
    void drawEntities(std::list<std::shared_ptr<Entity>>& entities, sf::RenderTarget& window);

    /// @brief Draws simplified representations of a list of Entity Objects to a sf::RenderTarget
    /// @details Draws all Entity Objects by generating a sf::RectangleShape based on the GameObject Types contained within the Entity
    /// @param entities A list of shared pointers to the Base class Entity
    /// @param window The render target onto which to draw
    void drawMiniEntities(std::list<std::shared_ptr<Entity>>& entities, sf::RenderTarget& window);
private:
    sf::Sprite spriteFromObject(Entity::gameObjPtr& gameObject);
    sf::RectangleShape miniIconFromObject(Entity::gameObjPtr& gameObject);
    TextureLoader _textureLoader;
};
#endif

/// @class EntityRenderer
/// @brief Renders Entities with varying detail to render targets