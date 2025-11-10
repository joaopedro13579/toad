// main.cpp
#include <SFML/Graphics.hpp>
#include <algorithm>
#include "projectile.h"

projectile::projectile()
{
    size[0]=5;
    size[1]=5;
    projetil.setFillColor(sf::Color::Red);
    projetil.setSize({size[0],size[1]});
}
void projectile::setPosition(float x, float y)
{
    projetil.setPosition(x, y);
}

projectile::~projectile()
{
}
