#ifndef SHAPE_H
#define SHAPE_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>


class Shape {
    protected:
        int id; //id
        sf::Color color; //kolor
        float angle; //kąt
        float outlineWidth; //obramowanie
        sf::Color fillColor; //wypełnienie koloru
    
    public: 
        //konstruktor
        Shape(int id, sf::Color color, float outlineWidth = 1.0f);
        //destruktor 
        virtual ~Shape() = default;

        //wirtualna funkcja draw()
        virtual void draw(sf::RenderTarget& target) const = 0;

        //gettery
        int getId() const;
        sf::Color getColor() const;
        float getAngle() const;
        float getOutlineWidth() const;

        //settery
        void setColor(sf::Color color);
        void setAngle(float angle);
        void setOutlineWidth(float width);
        void setFillColor(sf::Color color);
};

#endif