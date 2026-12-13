#ifndef CURVE_H
#define CURVE_H
#include "Shape.h"
#include <cmath>
#include <vector>

// class implemnting interface Shape
class Curve : public Shape {
    private:
        // placement of the object
        sf::Vector2f center; 
        float radiusX; 
        float radiusY; 
        float startAngle; 
        float endAngle; 
    
    public:
        Curve(int id, sf::Vector2f center, float radiusX, float radiusY, float startAngle, 
            float endAngle, sf::Color color, float outlineWidth = 5.0f);
    
        // drawing object on given target
        void draw(sf::RenderTarget& target) const override;

        // method returning basic inforamtion about object
        std::string toString() const override;  

        // setters
        void move(float x, float y) override;
        void resize(float x, float y) override;
        bool intersects(float minX, float minY, float maxX, float maxY) const override;
        void rotateAround(float cx, float cy, float angleDeg) override;
};
#endif // CURVE_H