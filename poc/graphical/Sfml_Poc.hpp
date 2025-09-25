/*
** EPITECH PROJECT, 2024
** BBOC
** File description:
** sfml
*/

#pragma once

#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

namespace BBOC {
    class Actor {
    public:
        int getId() const { return _id; }
        void setId(int id) { _id = id; }
        sf::Vector2f getPosition() const { return _position; }
        void setPosition(sf::Vector2f position) { _position = position; }
        sf::Vector2f getScale() const { return _scale; }
        void setScale(sf::Vector2f scale) { _scale = scale; }
        double getRotation() const { return _rotation; }
        void setRotation(double rotation) { _rotation = rotation; }
        sf::IntRect getRect() const { return _rect; }
        void setRect(sf::IntRect rect) { _rect = rect; }

    private:
        int _id;
        sf::Vector2f _position;
        sf::Vector2f _scale;
        sf::IntRect _rect;
        double _rotation;
    };
    
    class Component{
    public:
        ~Component() = default;
        Component() = default;
        void enable() {}
        void disable() {}
        void update(std::size_t delta) {}
    };

    class SFML_POC
    {
    public:
        SFML_POC();
        ~SFML_POC();
        void createWindow(int x = 800, int y = 600);
        void closeWindow();
        void setView(int x, int y);
        void setViewCenter(int x, int y);
        void setViewSize(int x, int y);
        void loadTextureFromFile(std::string file, sf::IntRect rect = sf::IntRect());
        void refreshWindow();
        void displayWindow();
        void displaySprite(std::string sprite_name, BBOC::Actor actor);
        void pre_update(int delta);
        void update(int delta, BBOC::Actor &actor, BBOC::Component &component);
        void post_update();
    private:
        sf::RenderWindow window;
        std::map<std::string, sf::Texture> textures;
        sf::View view;
        sf::Event event;
        double delta;
    };
}
