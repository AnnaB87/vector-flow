#include "Scene.h"
#include "Curve.h"
#include "Ellipse.h"
#include "Line.h"
#include "Rectangle.h"
#include <fstream>
#include <iostream>

Scene::Scene() 
    : x1_range(0), x2_range(1), y1_range(0), y2_range(0), 
      backgroundColor(sf::Color::Black), nextId(1) {}

void Scene::setRange(double x1, double y1, double x2, double y2)
{
    x1_range = x1;
    y1_range = y1;
    x2_range = x2;
    y2_range = y2;
}
void Scene::setBackground(sf::Color color)
{
    backgroundColor = color;
}

// creating shapes
void Scene::addLine(double x1, double y1, double x2, double y2, sf::Color color)
{
    shapes.push_back(std::make_unique<Line>(nextId++, sf::Vector2f(x1, y1), sf::Vector2f(x2, y2), color));
}
void Scene::addRectangle(double x1, double y1, double x2, double y2, sf::Color color)
{
    double width = x2 - x1;
    double height = y2 - y1;
    shapes.push_back(std::make_unique<Rectangle>(nextId++, sf::Vector2f(x1, y1), sf::Vector2f(width, height), color));
}
void Scene::addEllipse(double x, double y, double rx, double ry, sf::Color color)
{
    shapes.push_back(std::make_unique<Ellipse>(nextId++, sf::Vector2f(x, y), rx, ry, color));
}
void Scene::addCircle(double x, double y, double r, sf::Color color)
{
    addEllipse(x, y, r, r, color);
}
void Scene::addArc(double x, double y, double rx, double ry, double b, double e, sf::Color color)
{
    shapes.push_back(std::make_unique<Curve>(nextId++, sf::Vector2f(x, y), rx, ry, b, e, color));
}

// changing shapes
void Scene::fillObj(int id, sf::Color color)
{
    for(auto& s : shapes)
    {
        if(s->getId() == id)
        {
            s->setFillColor(color);
            break;
        }
    }
}
void Scene::fillAll(sf::Color color)
{
    for(auto& s : shapes)
        s->setFillColor(color);
}
void Scene::deleteObj(int id)
{
    shapes.erase(shapes.begin() + (id-1)); // not sure id id-1
}
void Scene::deleteAll()
{
    for(auto& s : shapes)
    {
        shapes.pop_back();
    }
}
void Scene::moveObj(int id, double x, double y)
{
    // needed shape->move
}
void Scene::moveAll(double x, double y)
{
    // needed shape->move
}
void Scene::rotateObj(int id, double x, double y, double a)
{
    for(auto& s : shapes)
    {
        if(s->getId() == id)
        {
            s->setAngle(s->getAngle() + a);
            break;
        }
    }
}
void Scene::rotateAll(double x, double y, double a)
{
    for(auto& s : shapes)
        s->setAngle(s->getAngle() + a);    
}

// not sure about showing
// it should be for some time only
// don't know if making outline thicker is good for this
void Scene::showObj(int id)
{
    for (auto& s : shapes)
    {
        if (s->getId() == id)
        {
            s->setOutlineWidth(s->getOutlineWidth() + 3.0f);
            break;
        }
    }
}
void Scene::showAll()
{
    for (auto& s : shapes)
    {
        s->setOutlineWidth(s->getOutlineWidth() + 3.0f);
    }
}

void Scene::clear()
{
    deleteAll();
    setRange(0, 0, 1, 1);
    backgroundColor = sf::Color::Black;
}

// files
void Scene::write(const std::string& file)
{
    std::ofstream outFile(file);
    if(!outFile.is_open()){
        std::cerr << "Cannot open file to write: " << file << std::endl;
        return;
    }

    // emm, do something? :D 

    outFile.close();
}
void Scene::read(const std::string& file)
{
    std::ifstream inFile(file);
    if (!inFile.is_open()) {
        std::cerr << "Cannot open file to read: " << file << std::endl;
        return;
    }

    // emm, do something? :D 

    inFile.close();    
}
void Scene::save(unsigned int w, unsigned int h, const std::string& file)
{
    // ignore for now
}

void Scene::draw(sf::RenderTarget& target) const
{
    for(const auto& s : shapes)
        s->draw(target);
}