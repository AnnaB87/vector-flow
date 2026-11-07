#pragma once
#include "Shape.h"

class Circle : public Shape {
    private:
        sf::Vector2f position; //współrzędne środka
        float radius; //promień
    
    public:
        //konstruktor
        Circle(int id, sf::Vector2f position, float radius, sf::Color color, float outlineWidth = 1.0f);

        //funkcja draw()
        void draw(sf::RenderTarget& target) const override;
        //funkcja move()
        void move(float x, float y) override;
        //funkcja toString()
        std::string toString() const override;

};
