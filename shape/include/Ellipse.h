#ifndef ELLIPSE_H
#define ELLIPSE_H

#include "Shape.h"
#include <cmath>

//Ellipse class implementing Shape
class Ellipse : public Shape{
    private:
        sf::Vector2f center; //środek elipsy
        float radiusX; //pozioma półoś
        float radiusY; //pionowa półoś

    public:
        //konstruktor
        Ellipse(int id, sf::Vector2f center, float radiusX, float radiusY, sf::Color color, 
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

#endif //ELLIPSE_H

