#include "Shape.h"

//konstruktor
Shape::Shape(int id, sf::Color color, float outlineWidth) : id(id), color(color), angle(0.0f), outlineWidth(outlineWidth), fillColor(sf::Color::Transparent) {}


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