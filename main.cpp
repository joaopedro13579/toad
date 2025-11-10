// main.cpp
#include <SFML/Graphics.hpp>
#include <algorithm>
#include "character.h"
#include "menu.h"
// Tunable gameplay constants
int main()
{
    sf::RenderWindow window(sf::VideoMode(800, 600), "SFML Jump Example");
    window.setVerticalSyncEnabled(true);

    // Simple ground line
    const float groundY = 500.f;
    Menu ob;
    bool left=false;
    float provel=1.5;
    Player player;
    bool menu = false;
    sf::Clock clock;
    sf::CircleShape alvo(80.f, 6);
    alvo.setFillColor(sf::Color::Blue);
    int vida=255;
    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        // --- Events
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::W)
                {
                    // When pressed, buffer the jump input (handles jump buffering)
                    player.pressJump();
                }
            }
            if(event.type==sf::Event::KeyPressed && event.key.code==sf::Keyboard::Escape)
            {
                if (menu)
                {
                    menu=false;
                }else{
                    menu=true;
                }
                
            }
            if (event.type==sf::Event::KeyPressed){
                if (event.key.code==sf::Keyboard::Enter)
                {
                    player.shot(player.direction);
                }
                
            }
            if (event.type == sf::Event::KeyReleased)
            {
                if (event.key.code == sf::Keyboard::W)
                {
                    // variable jump height: releasing space reduces upward velocity
                    player.releaseJump();
                }
            }
        }
        if (menu == false)
        {
            //alvo teste

            //
            
            
            // Optional: horizontal movement (left/right)
            float moveSpeed = 300.f;
            sf::Vector2f pos = player.body.getPosition();
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)){
                pos.x -= moveSpeed * dt;
                player.direction=-1;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)){
                pos.x += moveSpeed * dt;
                player.direction=1;
            }
            player.body.setPosition(pos);
            // Update physics & jumping
            player.update(dt, groundY);

            // Rendering
            window.clear(sf::Color(40, 40, 50));
            // ground
            sf::RectangleShape ground(sf::Vector2f(window.getSize().x, 8.f));
            ground.setPosition(0.f, groundY);
            ground.setFillColor(sf::Color(120, 80, 40));
            window.draw(ground);
            //projetil
            player.run(provel);
            player.draw(window);
            alvo.setPosition(500,300);
            //detector de colisao alvo-player
            sf::FloatRect playerBounds = player.getBody().getGlobalBounds();
            sf::FloatRect alvoBounds = alvo.getGlobalBounds();
            if (playerBounds.intersects(alvoBounds))
            {
                player.vida=player.vida-1;
                if (player.body.getPosition().y<=alvo.getPosition().y){
                player.body.setPosition(player.body.getPosition().x, player.body.getPosition().y);    
                }else if (player.body.getPosition().x<=alvo.getPosition().x){
                player.body.setPosition(alvo.getPosition().x-((player.body.getSize().x)/2)+10, player.body.getPosition().y);
                }else if(player.body.getPosition().x>=alvo.getPosition().x)
                {
                player.body.setPosition((alvo.getPosition().x+((player.body.getSize().x)/2)+150), player.body.getPosition().y);
                }
                
            }
            //detector de colisao projetil-alvo
                sf::FloatRect projetilBounds;
            for (int i = 0; i < 10; i++)
            {
                projetilBounds = player.projeteis[i].projetil.getGlobalBounds();
                if (projetilBounds.intersects(alvoBounds))
                {
                    player.deleteProjetil(i); // move projectile off-screen
                    sf::Color blueColor(0, 0, 255,vida);
                    vida=vida-10;
                    alvo.setFillColor(blueColor); // change alvo color on hit
                }
            }
            //
            window.draw(alvo);
            window.display();
        }
        else
        {
            ob.activate(window);
            ob.draw(window);
        }
    }
    return 0;
}
