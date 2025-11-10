#include "menu.h"

Menu::Menu()
{

}
void Menu::activate(sf::RenderWindow &window) {
    window.clear(sf::Color::Blue);
    float width = window.getSize().x;
    float height = window.getSize().y;
    state = "active";
    sf::RectangleShape start_button(sf::Vector2f(200, 50));
    start_button.setFillColor(sf::Color::Green);
    start_button.setPosition((width - start_button.getSize().x) / 2, ((height - start_button.getSize().y) / 2)-(height*25/100));
    window.draw(start_button);
    sf::Text start_text;
    start_text.setString("Start");
    start_text.setCharacterSize(40);
    start_text.setFillColor(sf::Color::White);
    start_text.setPosition(start_button.getPosition().x/2, start_button.getPosition().y /2);
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Error loading font" << std::endl;
    }
    start_text.setFont(font);
    window.draw(start_text);
}
void Menu::draw(sf::RenderWindow &window) {
    sf::CircleShape circle(50);
    circle.setFillColor(sf::Color::Green);
    circle.setPosition(100, 100);
    window.draw(circle);
}

string Menu::getstate() {
    return state;
}