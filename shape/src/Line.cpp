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

void Line::rotateAround(float cx, float cy, float angleDeg) 
{
    float rad = angleDeg * 3.14159265f / 180.f;
    float s = std::sin(rad);
    float c = std::cos(rad);

    auto rot = [&](sf::Vector2f& p) {
        float dx = p.x - cx;
        float dy = p.y - cy;
        p.x = cx + dx * c - dy * s;
        p.y = cy + dx * s + dy * c;
    };

    rot(start);
    rot(end);
    angle += angleDeg;
}