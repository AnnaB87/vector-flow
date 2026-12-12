#ifndef SHAPE_H
#define SHAPE_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>

// interface for classes of other shapes
// conatains basic informations about shapes
class Shape {
    protected:
        // fields with informations needed for every object, colors, borders 
        int id; 
        sf::Color color; 
        sf::Texture fillTexture;
        std::string texturePath;
        bool hasTexture = false;
        float angle; 
        float outlineWidth; 
        sf::Color fillColor; 
    
    public: 
        Shape(int id, sf::Color color, float outlineWidth = 5.0f);
        virtual ~Shape() = default;

        // virtual methods
        virtual void draw(sf::RenderTarget& target) const = 0;
        virtual bool intersects(float minX, float minY, float maxX, float maxY) const = 0;

        // getters
        int getId() const;
        sf::Color getColor() const;
        float getAngle() const;
        float getOutlineWidth() const;
        const std::string& getTexturePath() const;
        virtual std::string toString() const;

        // virtual move mothedos, moves object to given postion
        virtual void move(float x, float y) = 0;

        // virtual method to rotate object, relativly to given point, for given angle
        virtual void rotateAround(float cx, float cy, float angleDeg) = 0;

        // setters
        void setColor(sf::Color color);
        void setAngle(float angle);
        void setOutlineWidth(float width);
        void setFillColor(sf::Color color);
        void setFillTexture(const std::string& file);
        virtual void resize(float, float) = 0;
};

#endif