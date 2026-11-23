#include "Shape.h"

//konstruktor
Shape::Shape(int id, sf::Color color, float outlineWidth) : id(id), color(color), angle(0.0f), outlineWidth(outlineWidth), fillColor(sf::Color::Transparent) {}

//funkcja toString
std::string Shape::toString() const {
   // return "ID: " + std::to_string(id) + ", color RGB: (" + std::to_string(color.r) 
   // + ", " + std::to_string(color.g) + ", " + std::to_string(color.b) + ")" + ", angle: " 
   // + std::to_string(angle) + ", outline width: " + std::to_string(outlineWidth);
   return "ID: " + std::to_string(id);
}

//gettery
int Shape::getId() const {
    return id;
}

sf::Color Shape::getColor() const {
    return color;
}

float Shape::getAngle() const {
    return angle;
}
const std::string& Shape::getTexturePath() const {
    return texturePath;
}


//setterys
float Shape::getOutlineWidth() const {
    return outlineWidth;
}

void Shape::setColor(sf::Color newColor) {
    color = newColor;
}

void Shape::setAngle(float newAngle) {
    angle = newAngle;
}

void Shape::setOutlineWidth(float width) {
    outlineWidth = width;
}

void Shape::setFillColor(sf::Color newColor){
    fillColor = newColor;
}

void Shape::setFillTexture(const std::string& file)
{
    texturePath = file;
    hasTexture = false;

    const char* prefixes[] = {
        "textures/",
        "../textures/",
        "../../textures/"
    };

    for (const char* prefix : prefixes)
    {
        std::string candidate = std::string(prefix) + file;
        if (fillTexture.loadFromFile(candidate))
        {
            hasTexture = true;
            return;
        }
    }

    std::cerr << "Cannot load texture from textures/: " << file << std::endl;
}