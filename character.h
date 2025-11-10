#ifndef PLAYER_HPP
#define PLAYER_HPP
#include "projectile.h"
#include <SFML/Graphics.hpp>

class Player {
public:
    sf::RectangleShape body;
    sf::Vector2f velocity{0.f, 0.f};
    bool onGround{false};
    const float GRAVITY = 2000.f;           // pixels/sec^2
    const float JUMP_SPEED = 800.f;         // initial jump velocity (pixels/sec)
    const float MAX_FALL_SPEED = 2000.f;    // terminal velocity
    const float COYOTE_TIME = 0.12f;        // seconds after leaving ground when jump still allowed
    const float JUMP_BUFFER_TIME = 0.12f;   // seconds before landing that jump input is buffered
    const float SHORT_HOP_MULTIPLIER = 0.5f;// multiplier when releasing jump early
    float vida=100;
    // timers for coyote time & jump buffering
    float coyoteTimer = 0.f;
    float jumpBufferTimer = 0.f;

    projectile projeteis[10];
    int starter=0;
    int direction=0;
    Player();
    void draw(sf::RenderWindow& window);
    void update(float dt, float groundY);
    bool canJump() const;
    void pressJump();
    void doJump();
    void releaseJump();
    void shot(int dir);
    void run(float dt=1);
    void deleteProjetil(int i)
    {
        projeteis[i].setPosition(-100,-100);
    }
    // helper functions for external access
    const sf::RectangleShape& getBody() const { return body; }
};

#endif // PLAYER_HPP
