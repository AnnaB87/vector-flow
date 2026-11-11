#include "Scene.h"
#include "Curve.h"
#include "Ellipse.h"
#include "Line.h"
#include "Rectangle.h"
#include "Parser.h"
#include <fstream>
#include <imgui.h>
#include <iostream>

Scene::Scene() 
    : x1_range(0), x2_range(1), y1_range(0), y2_range(0), 
      backgroundColor(sf::Color::Black), nextId(1) {}

void Scene::setRange(float x1, float y1, float x2, float y2)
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
void Scene::addLine(float x1, float y1, float x2, float y2, sf::Color color)
{
    shapes.push_back(std::make_unique<Line>(nextId++, sf::Vector2f(x1, y1), sf::Vector2f(x2, y2), color));
}

void Scene::addRectangle(float x1, float y1, float x2, float y2, sf::Color color)
{
    float width = x2 - x1;
    float height = y2 - y1;
    shapes.push_back(std::make_unique<Rectangle>(nextId++, sf::Vector2f(x1, y1), sf::Vector2f(width, height), color));
}

void Scene::addEllipse(float x, float y, float rx, float ry, sf::Color color)
{
    shapes.push_back(std::make_unique<Ellipse>(nextId++, sf::Vector2f(x, y), rx, ry, color));
}

void Scene::addCircle(float x, float y, float r, sf::Color color)
{
    addEllipse(x, y, r, r, color);
}

void Scene::addArc(float x, float y, float rx, float ry, float b, float e, sf::Color color)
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
    shapes.erase(std::remove_if(
        shapes.begin(), shapes.end(), 
        [id](const std::unique_ptr<Shape>& s){
            return s->getId() == id;
        }), 
        shapes.end());
}

void Scene::deleteAll()
{
    shapes.clear();
}

void Scene::moveObj(int id, float x, float y)
{
    for(auto& s : shapes)
    {
        if(s->getId() == id)
            s->move(x,y);
    }
}

void Scene::moveAll(float x, float y)
{
    for(auto& s : shapes)
        s->move(x,y);
}

void Scene::rotateObj(int id, float x, float y, float a)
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

void Scene::rotateAll(float x, float y, float a)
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

    outFile << "range " << x1_range << " " << y1_range << " " << x2_range << " " << y2_range << "\n";
    outFile << "background " << std::hex << (int)backgroundColor.r << (int)backgroundColor.g << (int)backgroundColor.b << std::dec << "\n";
    for(const auto& s : shapes)
    {
        outFile << s->toString() << std::endl;
    }

    outFile.close();
}

void Scene::read(const std::string& file)
{
    std::ifstream inFile(file);
    if (!inFile.is_open()) {
        std::cerr << "Cannot open file to read: " << file << std::endl;
        return;
    }

    if (!m_parser) {
        std::cerr << "Parser is not set in Scene." << std::endl;
        return;
    }

    std::string line;
    while (std::getline(inFile, line))
    {
        if (line.empty()) 
            continue;
        m_parser->parseCommand(line);
    }

    inFile.close();    
}

void Scene::save(unsigned int w, unsigned int h, const std::string& file)
{
    sf::RenderTexture renderTexture;
    
    if (!renderTexture.resize({w, h})) {
        std::cerr << "Cannot create texture render." << std::endl;
        return;
    }

    renderTexture.clear(backgroundColor);
    draw(renderTexture);
    renderTexture.display();

    sf::Texture texture = renderTexture.getTexture();
    sf::Image image = texture.copyToImage();

    if (!image.saveToFile(file)) {
        std::cerr << "Failed to save file: " << file << std::endl;
    }
}

void Scene::draw(sf::RenderTarget& target) const
{   
    for(const auto& s : shapes)
        s->draw(target);
}

void Scene::infoObj() const
{
    for(const auto& s : shapes)
        ImGui::Text((s->toString()).data());
}