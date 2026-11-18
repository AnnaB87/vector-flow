#include "Line.h"
#include <iostream>

//konstruktor
Line::Line(int id, sf::Vector2f start, sf::Vector2f end, sf::Color color, 
    float outlineWidth) : Shape(id, color, outlineWidth), start(start), end(end){}

//funkcja draw
void Line::draw(sf::RenderTarget& target) const{
    float dx = end.x - start.x;
    float dy = end.y - start.y;

    float length = std::sqrt(dx * dx + dy * dy);
    float thickness = std::max(1.0f, outlineWidth);

    sf::RectangleShape shape({length, thickness});

    shape.setOrigin({length / 2.f, thickness / 2.f});

    shape.setPosition({(start.x + end.x) / 2.f, (start.y + end.y) / 2.f});

    float lineAngle = std::atan2(dy, dx) * 180.f / 3.14159265f;

    shape.setRotation(sf::degrees(lineAngle + angle));
    shape.setFillColor(color);

    if (!(fillTexture.getSize() == sf::Vector2u{0,0}))
    {
        shape.setFillColor(sf::Color::White);
        shape.setTexture(&fillTexture);
    }

    target.draw(shape);
}

//funkcja move
void Line::move(float x, float y) {
    start.x += x;
    start.y += y;

    end.x += x;
    end.y += y;
}

//funkcja toString
std::string Line::toString() const {
    return Shape::toString() + "Line: " + ", start: (" + std::to_string(start.x) 
    + ", " + std::to_string(start.y) + "), end: (" + std::to_string(end.x) + ", " 
    + std::to_string(end.y) + ")";
}

void Line::resize(float change_x, float change_y) 
{
    std::cout << end.x << " " << end.y << '\n';
    
    double x_len = start.x - end.x;
    x_len *= change_x;
    end.x += x_len;

    double y_len = start.y - end.y;
    y_len *= change_y;
    end.y += y_len;

    std::cout << end.x << " " << end.y << '\n';
}
std::string Line::toCommand() const
{
    float x1 = start.x;
    float y1 = start.y;
    float x2 = end.x;
    float y2 = end.y;

    std::stringstream ss;
    ss << std::hex << std::setfill('0') 
       << std::setw(2) << (int)color.r 
       << std::setw(2) << (int)color.g 
       << std::setw(2) << (int)color.b;

    return "line " + std::to_string(x1) + " " + std::to_string(y1) + " " + std::to_string(x2) + " " + std::to_string(y2) + " " + ss.str(); 
}

bool Line::intersects(float minX, float minY, float maxX, float maxY) const
{
    float minX_shape = std::min(start.x, end.x);
    float maxX_shape = std::max(start.x, end.x);
    float minY_shape = std::min(start.y, end.y);
    float maxY_shape = std::max(start.y, end.y);

    if(minX_shape < minX || maxX_shape > maxX || minY_shape < minY || maxY_shape > maxY)
        return false;
    return true;
}