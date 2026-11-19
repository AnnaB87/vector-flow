#ifndef CURVE_H
#define CURVE_H
#include "Shape.h"
#include <cmath>
#include <vector>

class Curve : public Shape {
    private:
        sf::Vector2f center; //środek
        float radiusX; //pozioma półoś
        float radiusY; //pionowa półoś
        float startAngle; //kąt początkowy łuku
        float endAngle; //kąt końcowy łuku
    
    public:
        //konstruktor
        Curve(int id, sf::Vector2f center, float radiusX, float radiusY, float startAngle, 
            float endAngle, sf::Color color, float outlineWidth = 5.0f);
    
        //funkcja draw()
        void draw(sf::RenderTarget& target) const override;
        //funkcja move()
        void move(float x, float y) override;
        //funkcja toString()
        std::string toString() const override;  

        void resize(float, float) override;
        bool intersects(float minX, float minY, float maxX, float maxY) const override;
        void rotateAround(float cx, float cy, float angleDeg) override;
};
#endif // CURVE_H