#pragma once
#include "Shape.h"
#include <cmath>
#include <algorithm>

class Line : public Shape{
    private:
        sf::Vector2f start; //początek
        sf::Vector2f end; //koniec

    public:
        //konstruktor
        Line(int id, sf::Vector2f start, sf::Vector2f end, sf::Color color, float outlineWidth = 1.0f);

        //funkcja draw
        void draw(sf::RenderTarget& target) const override;
        //funkcja move()
        void move(float x, float y) override;
        //funkcja toString()
        std::string toString() const override;
};
