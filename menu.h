#ifndef MENU_H
#define MENU_H
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <iostream>
using namespace std;

class Menu {
public:
    string state;
    Menu();
    void draw(sf::RenderWindow& window);
    string getstate();
    void activate(sf::RenderWindow& window);
};

#endif