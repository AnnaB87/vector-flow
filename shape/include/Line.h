#ifndef LINE_H
#define LINE_H

#include "Shape.h"
#include <cmath>
#include <algorithm>

//line class implementing Shape interface
class Line : public Shape{
    private:
        // placement of the object
        sf::Vector2f start; 
        sf::Vector2f end; 

    public:
        Line(int id, sf::Vector2f start, sf::Vector2f end, sf::Color color, 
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
#endif //LINE_H