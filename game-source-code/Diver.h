#ifndef DIVER_H
#define DIVER_H
#include "Pirhana.h"
#include "Player.h"
#include <memory>

class Diver : public Entity {
public:
    /// @brief Holds information on current captured Status
    /// @enum Status
    enum struct Status{
        Neutral,
        Captured,
        Falling,
        Saved,
        Landed,
    };

    /// @brief Constructor for Diver class
    /// @param position Initial Position
    Diver(sf::Vector2f position = sf::Vector2f(0.f,0.f));
    virtual void update(sf::Time dt) override;
    Status _status = Status::Neutral;
    /// @brief Used to check if the humanoid has been subsequently saved after being captured
    /// @return True if saved after capture, false if yet to be saved
    bool confirmLanded();

    /// @brief Gets a reference to the shared pointer of the Piranha captor.
    /// @return A reference to the shared pointer of the Piranha captor.
    std::shared_ptr<Pirhana>& getCaptor();

    /// @brief Gets a reference to the shared pointer of the Player savior.
    /// @return A reference to the shared pointer of the Player savior.
    std::shared_ptr<Player>& getSavior();

private:
    const sf::Vector2f _dimensions{5.f,32.f};
    gameObjPtr _diver;
    const float _bottomOffset = 50.f;
    const sf::Vector2f _capturedPosition = sf::Vector2f(0,40.f);
    virtual void move(const sf::Vector2f &movement) override;
    sf::Vector2f handleMovement(sf::Time dt);
    float size = 2.f;
    float movementSpeed = 50.f;
    std::shared_ptr<Pirhana> _captor;
    std::shared_ptr<Player> _savior;
};
#endif

/// @class Diver
/// @brief A passive Entity that can be abducted by a Pirhana. Is analagous to a Humanoid