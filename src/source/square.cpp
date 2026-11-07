#include "Square.h"

//konstruktor
Square::Square(int id, sf::Vector2f position, float side, sf::Color color, float outlineWidth) : Shape(id, color, outlineWidth), position(position), side(side){}

//funkcja draw
void Square::draw(sf::RenderTarget& target) const{
    sf::RectangleShape shape({side, side});

    shape.setOrigin({side / 2.f, side / 2.f});

    shape.setPosition({position.x + side / 2.f, position.y + side / 2.f});

    shape.setRotation(sf::degrees(angle));

    shape.setFillColor(fillColor);
    shape.setOutlineColor(color);
    shape.setOutlineThickness(outlineWidth);

    target.draw(shape);
}

//funkcja move 
void Square::move(float x, float y) {
    position.x += x;
    position.y += y;
}

//funkcja toString
std::string Square::toString() const {
    return "Square: " + Shape::toString() + ", position: (" + std::to_string(position. x) + ", " + std::to_string(position.y) + "), side: " + std::to_string(side);
}
