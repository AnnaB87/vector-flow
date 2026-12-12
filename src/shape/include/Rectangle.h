#ifndef RECT_H
#define RECT_H

#include "Shape.h"

//class rectangle implementing Shape interface
class Rectangle : public Shape{
    private:
        // placement of the object and size
        sf::Vector2f position; 
        sf::Vector2f size; 

    public:
        Rectangle(int id, sf::Vector2f position, sf::Vector2f size, sf::Color color, 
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


#endif //RECT_H