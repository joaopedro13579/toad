#ifndef PROJECTILE_H
#define PROJECTILE_H
#include <SFML/Graphics.hpp>
#include <algorithm>
class projectile
{
public:
    float posicao[2];
    int direction=0;
    projectile();
    float size[2];
    sf::RectangleShape projetil;
    void setPosition(float x, float y);
    ~projectile();
};
#endif