#include "Ellipse.h"

//konstruktor
Ellipse::Ellipse(int id, sf::Vector2f center, float radiusX, float radiusY, sf::Color color, float outlineWidth) 
: Shape(id, color, outlineWidth), center(center), radiusX(radiusX), radiusY(radiusY) {}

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

    target.draw(shape);
}

//funkcja move
void Ellipse::move(float x, float y) {
    center.x += x;
    center.y += y;
}

//funkcja toString
std::string Ellipse::toString() const {
    return "Ellipse: " + Shape::toString() + ", center: (" + std::to_string(center.x) + ", " + std::to_string(center.y) + "), radius X: " + std::to_string(radiusX) + ", radius Y: " + std::to_string(radiusY);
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
    
    if(radiusX == radiusY)
    {
        return "circle " + std::to_string(x) + " " + std::to_string(y) + " " + std::to_string(radiusX) + " " + ss.str()
            + "\n"
            + "fill " + std::to_string(id) + " " + sf.str(); 
    }
    else
    {
        return "ellipse " + std::to_string(x) + " " + std::to_string(y) + " " + std::to_string(radiusX) + " " + std::to_string(radiusY) + " " + ss.str()
            + "\n"
            + "fill " + std::to_string(id) + " " + sf.str();
    }
}