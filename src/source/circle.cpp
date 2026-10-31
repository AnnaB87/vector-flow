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