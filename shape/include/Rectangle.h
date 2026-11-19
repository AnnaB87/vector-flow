#ifndef RECT_H
#define RECT_H

#include "Shape.h"

//class rectangle implementing Shape interface
class Rectangle : public Shape{
    private:
        sf::Vector2f position; //pozycja
        sf::Vector2f size; //rozmiar

    public:
        //konstruktor
        Rectangle(int id, sf::Vector2f position, sf::Vector2f size, sf::Color color, 
            float outlineWidth = 5.0f);

        //funkcja draw
        void draw(sf::RenderTarget& target) const override;
        //funkcja move()
        void move(float x, float y) override;
        //funkcja toString()
        std::string toString() const override;

        void resize(float, float) override;
        bool intersects(float minX, float minY, float maxX, float maxY) const override;
        void rotateAround(float cx, float cy, float angleDeg) override;
};


#endif //RECT_H