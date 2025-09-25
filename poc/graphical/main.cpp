/*
** EPITECH PROJECT, 2024
** BBOC
** File description:
** main
*/

#include "Sfml_Poc.hpp"

int main()
{
    BBOC::SFML_POC sfml_poc;
    sfml_poc.createWindow(1920, 1080);

    BBOC::Actor actor;
    actor.setId(1);
    actor.setPosition(sf::Vector2f(480, 0));
    actor.setScale(sf::Vector2f(1, 1));
    actor.setRotation(0);

    sfml_poc.loadTextureFromFile("../assets/r-typesheet5.gif");

    sf::Clock clock;
    sf::Time elapsedTime;
    sf::IntRect textureRect(0, 0, 33, 33);

    BBOC::Component component;

    while (1)
    {
        elapsedTime = clock.getElapsedTime();

        if (elapsedTime.asMilliseconds() > 100) {
            if (textureRect.left > 6 * 33) {
                textureRect.left = 0;
            } else {
                textureRect.left += 33;
            }
                actor.setPosition(sf::Vector2f(actor.getPosition().x - 8, actor.getPosition().y));
                if (actor.getPosition().x < -33*4) {
                    actor.setPosition(sf::Vector2f(480, 0));
                }
            actor.setRect(textureRect);
            clock.restart();
        }

        sfml_poc.pre_update(0);
        sfml_poc.update(0, actor, component);
        sfml_poc.displayWindow();
    }
    
    return 0;
}