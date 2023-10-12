#ifndef SPLASHSCREEN_H
#define SPLASHSCREEN_H
#include <SFML/Graphics.hpp>
#include <map>
#include <memory>
#include "StateManager.h"
#include "State.h"
#include "MainMenu.h"

class SplashScreen : public State
{
public:
    SplashScreen(){};
    bool exit(){return true;}
    virtual bool start() override;
    virtual void update(sf::Time dt) override;
    virtual void handleEvents(sf::Event& event) override;
    virtual void handleInputs(sf::Keyboard::Key key, bool state) override;
    virtual void render() override;
private:
    typedef std::map<std::string, std::shared_ptr<AniText>> TextMap;
    typedef std::map<std::string, sf::Texture> TextureMap;
    typedef std::map<std::string, std::shared_ptr<AniSprite>> SpriteMap;
    typedef std::shared_ptr<Animatable> animatablePtr;
    typedef std::vector<animatablePtr> animationGroup;
    template <typename T>
    void drawObjects(std::map<std::string,T>& map);
    void addToAnimGroup(animationGroup& group, animatablePtr target);
    sf::Font titleFont;
    TextMap textMap;
    TextureMap textures;
    SpriteMap sprites;
    StateManager* sm = StateManager::get();

    const float horizontalScreenSize = 1600.f;
    const float verticalScreenSize = 900.f;
    sf::View baseView{sf::Vector2f(horizontalScreenSize/2,verticalScreenSize/2),
        sf::Vector2f(horizontalScreenSize, verticalScreenSize)};
    
    animationGroup _toWiggle;
    animationGroup _toLerpBlueRed;
};
#endif

/// @class SplashScreen
/// @brief A State shown initially to the User, indicating the controls for the game.