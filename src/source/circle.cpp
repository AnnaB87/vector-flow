#include "Circle.h"

//konstruktor
Circle::Circle(int id, sf::Vector2f position, float radius, sf::Color color, float outlineWidth) : Shape(id, color, outlineWidth), position(position), radius(radius) {}

//funkcja draw
void Circle::draw(sf::RenderTarget& target) const {
    sf::CircleShape shape(radius);

    shape.setOrigin({radius, radius});
    shape.setPosition(position);
    shape.setRotation(sf::degrees(angle));

    shape.setFillColor(fillColor);
    shape.setOutlineColor(color);
    shape.setOutlineThickness(outlineWidth);

    target.draw(shape);
}

//funkcja move
void Circle::move(float x, float y){
    position.x += x;
    position.y += y;
}

//funkcja toString
std::string Circle::toString() const {
    return "Circle: " + Shape::toString() + ", position: (" + std::to_string(position.x) + ", " + std::to_string(position.y) + "), size: (" + std::to_string(size.x) + ", " + std::to_string(position.y) + "), radius: " + std::to_string(radius);
}
