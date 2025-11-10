#include "character.h"
#include <algorithm>
#include <iostream>

Player::Player() {
    body.setSize({50.f, 90.f});
    body.setOrigin(body.getSize() / 2.f);
    body.setPosition(400.f, 300.f);
    body.setFillColor(sf::Color::Green);
}
void Player::shot(int dir)
{
    projectile projetil;
    projetil.direction=dir;
    projetil.setPosition(body.getPosition().x, body.getPosition().y);
    projeteis[starter]=projetil;
    starter=starter+1;
    if (starter>=10){starter=0;}
}
void Player::draw(sf::RenderWindow& window){
    if (vida>=0)
    {
    sf::RectangleShape barra;
    barra.setFillColor(sf::Color::Red);
    barra.setSize(sf::Vector2f(vida,10));
    barra.setPosition(sf::Vector2f(10,10));
    window.draw(body);
    window.draw(barra);
    }
    for (int i = 0; i < 10; i++)
    {
        window.draw(projeteis[i].projetil);
    }
}

void Player::update(float dt, float groundY) {
    // Apply gravity
    velocity.y += GRAVITY * dt;
    if (velocity.y > MAX_FALL_SPEED) velocity.y = MAX_FALL_SPEED;

    // Integrate position
    body.move(velocity * dt);

    // Ground collision check (simple: snap to ground)
    float bottom = body.getPosition().y + body.getSize().y / 2.f;
    if (bottom >= groundY) {
        // landed
        body.setPosition(body.getPosition().x, groundY - body.getSize().y / 2.f);
        velocity.y = 0.f;
        if (!onGround) {
            // just landed
        }
        onGround = true;
        coyoteTimer = COYOTE_TIME; // reset coyote time while grounded
    } else {
        // in air
        if (onGround) {
            // just left ground
            coyoteTimer = COYOTE_TIME;
        }
        onGround = false;
    }

    // decrease timers
    if (coyoteTimer > 0.f) coyoteTimer = std::max(0.f, coyoteTimer - dt);
    if (jumpBufferTimer > 0.f) jumpBufferTimer = std::max(0.f, jumpBufferTimer - dt);

    // If we have a buffered jump and are allowed to jump now, consume it.
    if (jumpBufferTimer > 0.f && canJump()) {
        doJump();
        jumpBufferTimer = 0.f;
    }
}
void Player::run(float dt)
{
    for (int i = 0; i < 10; i++)
    {
        projeteis[i].projetil.move(projeteis[i].direction*5*dt,0);
    }
}
bool Player::canJump() const {
    // Allow jump if on ground or within coyote time window
    return onGround || coyoteTimer > 0.f;
}

void Player::pressJump() {
    // Buffer input so an early-press before landing works
    jumpBufferTimer = JUMP_BUFFER_TIME;
}

void Player::doJump() {
    velocity.y = -JUMP_SPEED;
    onGround = false;
    coyoteTimer = 0.f;
}

void Player::releaseJump() {
    // Variable jump height: if still moving upwards, cut upward velocity
    if (velocity.y < 0.f) {
        velocity.y *= SHORT_HOP_MULTIPLIER;
    }
}
