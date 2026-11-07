#pragma once
#include "Shape.h"

class Square : public Shape{
    private:
        sf::Vector2f position; //pozycja
        float side; //bok

    public:
        //konstruktor
        Square(int id, sf::Vector2f position, float side, sf::Color color, float outlineWidth = 1.0f);

        //funkcja draw
        void draw(sf::RenderTarget& target) const override;
        //funkcja move()
        void move(float x, float y) override;
        //funkcja toString()
        std::string toString() const override;
};
