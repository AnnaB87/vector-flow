#include "Rectangle.h"

//konstruktor
Rectangle::Rectangle(int id, sf::Vector2f position, sf::Vector2f size, sf::Color color, float outlineWidth) : Shape(id, color, outlineWidth), position(position), size(size){}

//funkcja draw
void Rectangle::draw(sf::RenderTarget& target) const{
    sf::RectangleShape shape(size);

    shape.setOrigin({size.x / 2.f, size.y / 2.f});

    shape.setPosition({ position.x + size.x / 2.f, position.y + size.y / 2.f});

    shape.setRotation(sf::degrees(angle));

    shape.setFillColor(fillColor);
    shape.setOutlineColor(color);
    shape.setOutlineThickness(outlineWidth);

    target.draw(shape);
}