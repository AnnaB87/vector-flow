#ifndef LINE_H
#define LINE_H

#include "Shape.h"
#include <cmath>
#include <algorithm>

//line class implementing Shape interface
class Line : public Shape{
    private:
        sf::Vector2f start; //początek
        sf::Vector2f end; //koniec

    public:
        //konstruktor
        Line(int id, sf::Vector2f start, sf::Vector2f end, sf::Color color, 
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
#endif //LINE_H