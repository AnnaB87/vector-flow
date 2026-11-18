#include "Curve.h"

//konstruktor
Curve::Curve(int id, sf::Vector2f center, float radiusX, float radiusY, float startAngle, 
    float endAngle, sf::Color color, float outlineWidth) : Shape(id, color, outlineWidth), 
    center(center), radiusX(radiusX), radiusY(radiusY), startAngle(startAngle), 
    endAngle(endAngle) {}

//funkcja draw
void Curve::draw(sf::RenderTarget& target) const{
    const float PI = 3.14159265f;
    const int segments = 100;

    std::vector<sf::Vertex> vertices;

    sf::Transform transform;
    transform.translate(center);
    transform.rotate(sf::degrees(angle));
    transform.translate(-center);

    for (int i = 0; i <= segments; ++i){
        float t = static_cast<float>(i) / segments;

        float a = (startAngle + t * (endAngle - startAngle)) * PI / 180.f;

        sf::Vector2f point(center.x + radiusX * std::cos(a), center.y - radiusY * std::sin(a));

        sf::Vertex vertex;
        vertex.position = transform.transformPoint(point);
        vertex.color = color;
        vertices.push_back(vertex);
    }

    target.draw(vertices.data(), vertices.size(), sf::PrimitiveType::LineStrip);
}

//metoda move
void Curve::move(float x, float y) {
    center.x += x;
    center.y += y;
}

//metoda toString
std::string Curve::toString() const {
    return Shape::toString() + "Curve: " + ", center: (" + std::to_string(center.x) + ", " 
    + std::to_string(center.y) + "), radius X: " + std::to_string(radiusX) + ", radius Y: " 
    + std::to_string(radiusY) + ", start angle: " + std::to_string(startAngle) + ", end angle: " 
    + std::to_string(endAngle);
}

void Curve::resize(float change_x, float change_y) 
{
    radiusX *= change_x;
    radiusY *= change_y;
}

std::string Curve::toCommand() const
{
    float x = center.x;
    float y = center.y;

    std::stringstream ss;
    ss << std::hex << std::setfill('0') 
       << std::setw(2) << (int)color.r 
       << std::setw(2) << (int)color.g 
       << std::setw(2) << (int)color.b;

    return "arc " + std::to_string(x) + " " + std::to_string(y) + " " + std::to_string(radiusX) + " " + std::to_string(radiusY) + " " 
            + std::to_string(startAngle) + " " + std::to_string(endAngle) + " " + ss.str();
}

bool Curve::intersects(float minX, float minY, float maxX, float maxY) const
{
    float minX_shape = center.x - radiusX;
    float maxX_shape = center.x + radiusX;
    float minY_shape = center.y - radiusY;
    float maxY_shape = center.y + radiusY;

    if(minX_shape < minX || maxX_shape > maxX || minY_shape < minY || maxY_shape > maxY)
        return false;
    return true;
}