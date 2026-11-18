#include "Ellipse.h"

//konstruktor
Ellipse::Ellipse(int id, sf::Vector2f center, float radiusX, float radiusY, sf::Color color, 
    float outlineWidth)  : Shape(id, color, outlineWidth), center(center), 
    radiusX(radiusX), radiusY(radiusY) {}

//funckja draw
void Ellipse::draw(sf::RenderTarget& target) const{
    const int pointCount = 100;

    sf::ConvexShape shape(static_cast<std::size_t>(pointCount));

    for (int i = 0; i < pointCount; ++i){
        float a = 2.f * 3.14159265f * i / pointCount;

        shape.setPoint(i, {radiusX + radiusX * std::cos(a), radiusY + radiusY * std::sin(a)});
    }

    shape.setOrigin({radiusX, radiusY});
    shape.setPosition(center);
    shape.setRotation(sf::degrees(angle));

    shape.setFillColor(fillColor);
    shape.setOutlineColor(color);
    shape.setOutlineThickness(outlineWidth);

    if(hasTexture)
    {
        shape.setFillColor(sf::Color::White);
        shape.setTexture(&fillTexture);
    }

    target.draw(shape);
}

//funkcja move
void Ellipse::move(float x, float y) {
    center.x += x;
    center.y += y;
}

//funkcja toString
std::string Ellipse::toString() const {
    return Shape::toString() + "Ellipse: " + ", center: (" + std::to_string(center.x) + ", " 
    + std::to_string(center.y) + "), radius X: " + std::to_string(radiusX) + ", radius Y: " 
    + std::to_string(radiusY);
}

void Ellipse::resize(float change_x, float change_y) 
{
    radiusX *= change_x;
    radiusY *= change_y;
}

std::string Ellipse::toCommand() const
{
    float x = center.x;
    float y = center.y;

    std::stringstream ss, sf;
    ss << std::hex << std::setfill('0') 
       << std::setw(2) << (int)color.r 
       << std::setw(2) << (int)color.g 
       << std::setw(2) << (int)color.b;
    sf << std::hex << std::setfill('0')
       << std::setw(2) << (int)fillColor.r 
       << std::setw(2) << (int)fillColor.g 
       << std::setw(2) << (int)fillColor.b; 

    return "ellipse " + std::to_string(x) + " " + std::to_string(y) + " " + std::to_string(radiusX) + " " + std::to_string(radiusY) + " " + ss.str()
            + "\n"
            + "fill " + std::to_string(id) + " " + sf.str(); 
}

bool Ellipse::intersects(float minX, float minY, float maxX, float maxY) const
{
    float minX_shape = center.x - radiusX;
    float maxX_shape = center.x + radiusX;
    float minY_shape = center.y - radiusY;
    float maxY_shape = center.y + radiusY;

    if(minX_shape < minX || maxX_shape > maxX || minY_shape < minY || maxY_shape > maxY)
        return false;
    return true;
}