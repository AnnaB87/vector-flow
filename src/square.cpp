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