#include "Scene.h"

Scene::Scene() 
    : x1_range(0), x2_range(1), y1_range(0), y2_range(0), 
      backgroundColor(sf::Color::Black), nextId(1) {}

void Scene::setRange(double x1, double y1, double x2, double y2)
{

}
void Scene::setBackground(sf::Color color)
{

}

// creating shapes
void Scene::addLine(double x1, double y1, double x2, double y2, sf::Color color)
{

}
void Scene::addRectangle(double x1, double y1, double x2, double y2, sf::Color color)
{

}
void Scene::addCircle(double x, double y, double r, sf::Color color)
{
    
}
void Scene::addEllipse(double x, double y, double rx, double ry, sf::Color color)
{
    
}
void Scene::addArc(double x, double y, double rx, double ry, double b, double e)
{
    
}

// changing shapes
void Scene::fillObj(int id, sf::Color color)
{
    
}
void Scene::fillAll(sf::Color color)
{
    
}
void Scene::deleteObj(int id)
{
    
}
void Scene::deleteAll()
{
    
}
void Scene::moveObj(int id, double x, double y)
{
    
}
void Scene::moveAll(double x, double y)
{
    
}
void Scene::rotateObj(int id, double x, double y, double a)
{
    
}
void Scene::rotateAll(double x, double y, double a)
{
    
}
void Scene::showObj(int id)
{
    
}
void Scene::showAll()
{
    
}

void Scene::clear()
{
    
}

// files
void Scene::write(const std::string& file)
{
    
}
void Scene::read(const std::string& file)
{
    
}
void Scene::save(double w, double h, const std::string& file)
{
    
}

void Scene::draw(sf::RenderTarget& target) const
{
    
}