/*
** EPITECH PROJECT, 2024
** BBOC
** File description:
** sfml
*/

#include "Sfml_Poc.hpp"

BBOC::SFML_POC::SFML_POC()
{
    createWindow();
}

BBOC::SFML_POC::~SFML_POC()
{
}

void BBOC::SFML_POC::createWindow(int x, int y)
{
    window.create(sf::VideoMode(x, y), "SFML_POC window");
    view.setSize(x / 4, y / 4);
    view.setCenter(x / 8, y / 8);
    window.setView(view);
}

void BBOC::SFML_POC::refreshWindow()
{
    window.clear();
}

void BBOC::SFML_POC::displayWindow()
{
    window.display();
}

void BBOC::SFML_POC::closeWindow()
{
    window.close();
}

void BBOC::SFML_POC::setView(int x, int y)
{
    view.setCenter(x, y);
    window.setView(view);
}

void BBOC::SFML_POC::setViewCenter(int x, int y)
{
    view.setCenter(x, y);
    window.setView(view);
}

void BBOC::SFML_POC::setViewSize(int x, int y)
{
    view.setSize(x, y);
    window.setView(view);
}

void BBOC::SFML_POC::loadTextureFromFile(std::string file, sf::IntRect rect)
{
    sf::Texture texture;
    texture.loadFromFile(file, rect);
    textures[file] = texture;
}

void BBOC::SFML_POC::displaySprite(std::string sprite_name, BBOC::Actor actor)
{
    sf::Sprite sprite;
    sprite.setTexture(textures[sprite_name]);
    sprite.setPosition(actor.getPosition());
    sprite.setScale(actor.getScale());
    sprite.setRotation(actor.getRotation());
    sprite.setTextureRect(actor.getRect());
    window.draw(sprite);
}

void BBOC::SFML_POC::pre_update(int delta)
{
    refreshWindow();
    // ! event system here 

    while (window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
            window.close();
    }
}

void BBOC::SFML_POC::update(int delta, BBOC::Actor &actor, BBOC::Component &component)
{
    displaySprite("../assets/r-typesheet5.gif", actor);
}

void BBOC::SFML_POC::post_update()
{
    displayWindow();
}