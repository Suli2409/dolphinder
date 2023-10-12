#ifndef MAINMENU_H
#define MAINMENU_H
#include <SFML/Graphics.hpp>
#include <vector>
#include "StateManager.h"
#include "State.h"
#include "GamePlay.h"
#include "SplashScreen.h"
#include "ScoreScreen.h"

class MainMenu : public State
{
public:
    MainMenu(){};
    bool exit() { return true; }
    virtual bool start() override;
    virtual void update(sf::Time dt = sf::seconds(1.0f)) override;
    virtual void handleEvents(sf::Event &event) override;
    virtual void handleInputs(sf::Keyboard::Key key, bool state) override;
    virtual void render() override;

private:
    typedef std::map<std::string, AniText> TextMap;
    typedef std::map<std::string, sf::Texture> TextureMap;
    typedef std::map<std::string, AniSprite> SpriteMap;
    template <typename T>
    void drawObjects(std::map<std::string,T>& map);
    sf::Font titleFont;
    TextMap textMap;
    TextureMap textures;
    SpriteMap sprites;
    std::vector<AniText*> menuItems;
    int currentMenuItem = 0;
    StateManager *sm = StateManager::get();

    const float horizontalScreenSize = 1600.f;
    const float verticalScreenSize = 900.f;
    sf::View baseView{sf::Vector2f(horizontalScreenSize/2,verticalScreenSize/2),
        sf::Vector2f(horizontalScreenSize, verticalScreenSize)};
};
#endif

/// @class MainMenu
/// @brief A State which allows for selectable options to move between States or Start the game