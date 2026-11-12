#include "Rectangle.h"

//konstruktor
Rectangle::Rectangle(int id, sf::Vector2f position, sf::Vector2f size, 
    sf::Color color, float outlineWidth) : Shape(id, color, outlineWidth),
    position(position), size(size){}

//funkcja draw
void Rectangle::draw(sf::RenderTarget& target) const{
    sf::RectangleShape shape(size);

    shape.setOrigin({size.x / 2.f, size.y / 2.f});

    shape.setPosition({ position.x + size.x / 2.f, position.y + size.y / 2.f});

    shape.setRotation(sf::degrees(angle));

    shape.setFillColor(fillColor);
    
    if (!(fillTexture.getSize() == sf::Vector2u{0,0}))
    {
        shape.setFillColor(sf::Color::White);
        shape.setTexture(&fillTexture);
    }

    shape.setOutlineColor(color);
    shape.setOutlineThickness(outlineWidth);

    target.draw(shape);
}

//funkcja move
void Rectangle::move(float x, float y){
    position.x += x;
    position.y += y;
}

//funkcja toString()
std::string Rectangle::toString() const {
    return "Rectangle: " + Shape::toString() + ", position: (" + std::to_string(position.x) 
    + ", " + std::to_string(position.y) + "), size: (" + std::to_string(size.x) + ", " 
    + std::to_string(size.y) + ")";
}


void Rectangle::resize(float change_x, float change_y) 
{
    size.x *= change_x;
    size.y *= change_y;
}