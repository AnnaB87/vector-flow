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
    
    if(hasTexture)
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
    return Shape::toString() + "Rectangle: " + ", position: (" + std::to_string(position.x) 
    + ", " + std::to_string(position.y) + "), size: (" + std::to_string(size.x) + ", " 
    + std::to_string(size.y) + ")";
}

void Rectangle::resize(float change_x, float change_y) 
{
    size.x *= change_x;
    size.y *= change_y;
}

std::string Rectangle::toCommand() const
{
    float x1 = position.x;
    float y1 = position.y;
    float x2 = position.x + size.x;
    float y2 = position.y + size.y;

    std::stringstream ss, sf;
    ss << std::hex << std::setfill('0') 
       << std::setw(2) << (int)color.r 
       << std::setw(2) << (int)color.g 
       << std::setw(2) << (int)color.b;
    sf << std::hex << std::setfill('0')
       << std::setw(2) << (int)fillColor.r 
       << std::setw(2) << (int)fillColor.g 
       << std::setw(2) << (int)fillColor.b; 
    

    return "rectangle " + std::to_string(x1) + " " + std::to_string(y1) + " " + std::to_string(x2) + " " + std::to_string(y2) + " " + ss.str()
            + "\n"
            + "fill " + std::to_string(id) + " " + sf.str(); 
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