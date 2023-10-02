#ifndef DIVER_H
#define DIVER_H
#include "Pirhana.h"
#include "Player.h"
#include <memory>

class Diver : public Entity {
public:
    enum struct Status{
        Neutral,
        Captured,
        Falling,
        Saved,
        Landed,
    };
    Diver(sf::Vector2f position = sf::Vector2f(0.f,0.f));
    virtual void update(sf::Time dt) override;
    sf::Vector2f handleMovement(sf::Time dt);
    Status _status = Status::Neutral;
    bool confirmLanded();
    std::shared_ptr<Pirhana> _captor;
    std::shared_ptr<Player> _savior;
private:
    const sf::Vector2f _dimensions{5.f,32.f};
    gameObjPtr _diver;
    const float _bottomOffset = 50.f;
    const sf::Vector2f _capturedPosition = sf::Vector2f(0,40.f);
    virtual void move(const sf::Vector2f &movement) override;
    float size = 2.f;
    float movementSpeed = 50.f;
};
#endif