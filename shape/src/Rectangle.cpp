#include "Rectangle.h"

Rectangle::Rectangle(int id, sf::Vector2f position, sf::Vector2f size, 
    sf::Color color, float outlineWidth) : Shape(id, color, outlineWidth),
    position(position), size(size){}

void Rectangle::draw(sf::RenderTarget& target) const{
    sf::RectangleShape shape(size);

    shape.setOrigin({size.x / 2.f, size.y / 2.f});

    shape.setPosition({ position.x + size.x / 2.f, position.y + size.y / 2.f});

    shape.setRotation(sf::degrees(angle));

    shape.setFillColor(fillColor);
    
    if(hasTexture)
    {
        shape.setFillColor(sf::Color::White);
        shape.setTexture(&fillTexture);
    }

    shape.setOutlineColor(color);
    shape.setOutlineThickness(outlineWidth);

    target.draw(shape);
}

void Rectangle::move(float x, float y){
    position.x += x;
    position.y += y;
}

std::string Rectangle::toString() const {
    return Shape::toString() + "Rectangle " + std::to_string(position.x) 
    + ", " + std::to_string(position.y);// + ", position: (" + std::to_string(position.x) 
    //+ ", " + std::to_string(position.y) + "), size: (" + std::to_string(size.x) + ", " 
    //+ std::to_string(size.y) + ")";
}

void Rectangle::resize(float change_x, float change_y) 
{
    size.x *= change_x;
    size.y *= change_y;
}

bool Rectangle::intersects(float minX, float minY, float maxX, float maxY) const
{
    float minX_shape = std::min(position.x, position.x + size.x);
    float maxX_shape = std::max(position.x, position.x + size.x);
    float minY_shape = std::min(position.y, position.y + size.y);
    float maxY_shape = std::max(position.y, position.y + size.y);

    if(minX_shape < minX || maxX_shape > maxX || minY_shape < minY || maxY_shape > maxY)
        return false;
    return true;
}

void Rectangle::rotateAround(float cx, float cy, float angleDeg) 
{
    float rad = angleDeg * 3.14159265f / 180.f;
    float s = std::sin(rad);
    float c = std::cos(rad);

    float dx = position.x - cx;
    float dy = position.y - cy;
    position.x = cx + dx * c - dy * s;
    position.y = cy + dx * s + dy * c;

    angle += angleDeg;
}