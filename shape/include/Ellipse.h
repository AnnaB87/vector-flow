#ifndef ELLIPSE_H
#define ELLIPSE_H

#include "Shape.h"
#include <cmath>

// Ellipse class implementing Shape
class Ellipse : public Shape{
    private:
    // placement of the object
        sf::Vector2f center; 
        float radiusX; 
        float radiusY; 

    public:
        Ellipse(int id, sf::Vector2f center, float radiusX, float radiusY, sf::Color color, 
            float outlineWidth = 5.0f);

        // drawing object on given target
        void draw(sf::RenderTarget& target) const override;

        // method returning basic inforamtion about object
        std::string toString() const override;

        // setters
        void move(float x, float y) override;
        void resize(float, float) override;
        bool intersects(float minX, float minY, float maxX, float maxY) const override;
        void rotateAround(float cx, float cy, float angleDeg) override;
};

#endif //ELLIPSE_H

