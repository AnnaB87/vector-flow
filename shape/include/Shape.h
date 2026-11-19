#ifndef SHAPE_H
#define SHAPE_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>

//interface for classes of other shapes
//conatains basic informations about shapes
class Shape {
    protected:
        int id; //id
        sf::Color color; //kolor
        sf::Texture fillTexture;
        std::string texturePath;
        bool hasTexture = false;
        float angle; //kąt
        float outlineWidth; //obramowanie
        sf::Color fillColor; //wypełnienie koloru
    
    public: 
        //konstruktor
        Shape(int id, sf::Color color, float outlineWidth = 5.0f);
        //destruktor 
        virtual ~Shape() = default;

        //wirtualna funkcja draw()
        virtual void draw(sf::RenderTarget& target) const = 0;
        //wirtualna metoda move()
        virtual void move(float x, float y) = 0;
        //wirtualna metoda toString()
        virtual std::string toString() const;
        // virtual method for intersecting shapes
        virtual bool intersects(float minX, float minY, float maxX, float maxY) const = 0;
        virtual void rotateAround(float cx, float cy, float angleDeg) = 0;

        //getters
        int getId() const;
        sf::Color getColor() const;
        float getAngle() const;
        float getOutlineWidth() const;
        const std::string& getTexturePath() const;

        //setters
        void setColor(sf::Color color);
        void setAngle(float angle);
        void setOutlineWidth(float width);
        void setFillColor(sf::Color color);
        void setFillTexture(const std::string& file);
        virtual void resize(float, float) = 0;
};

#endif