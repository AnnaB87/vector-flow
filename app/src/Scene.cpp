#include "Scene.h"
#include "Curve.h"
#include "Ellipse.h"
#include "Line.h"
#include "Rectangle.h"
#include "Parser.h"
#include <fstream>
#include <imgui.h>
#include <iostream>
#include <SFML/OpenGL.hpp>

Scene::Scene() 
    : x1_range(0), x2_range(1), y1_range(0), y2_range(1), 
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
    validateBounds(std::min(x1,x2), std::min(y1,y2), std::max(x1,x1), std::max(y1,y2));
    shapes.push_back(std::make_unique<Line>(nextId++, sf::Vector2f(x1, y1), sf::Vector2f(x2, y2), color));
}

void Scene::addRectangle(float x1, float y1, float x2, float y2, sf::Color color)
{
    validateBounds(std::min(x1,x2), std::min(y1,y2), std::max(x1,x1), std::max(y1,y2));
    float width = x2 - x1;
    float height = y2 - y1;
    shapes.push_back(std::make_unique<Rectangle>(nextId++, sf::Vector2f(x1, y1), sf::Vector2f(width, height), color));
}

void Scene::addEllipse(float x, float y, float rx, float ry, sf::Color color)
{
    validateBounds(x - rx, y - ry, x + rx, y + ry);
    shapes.push_back(std::make_unique<Ellipse>(nextId++, sf::Vector2f(x, y), rx, ry, color));
}

void Scene::addCircle(float x, float y, float r, sf::Color color)
{
    addEllipse(x, y, r, r, color);
}

void Scene::addArc(float x, float y, float rx, float ry, float b, float e, sf::Color color)
{
    validateBounds(x - rx, y - ry, x + rx, y + ry);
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

void Scene::showObj(int id)
{
    highlightedId = id;
    isShowingSingle = true;
    showAllFlag = false;
    showClock.restart();
}

void Scene::showAll()
{
    showAllFlag = true;
    isShowingSingle = false;
    showClock.restart();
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
    std::stringstream ssBg;
    ssBg << std::hex << std::setfill('0') 
         << std::setw(2) << (int)backgroundColor.r 
         << std::setw(2) << (int)backgroundColor.g 
         << std::setw(2) << (int)backgroundColor.b;
    outFile << "background " << ssBg.str() << "\n";

    for(const auto& s : shapes)
    {
        outFile << s->toCommand() << std::endl;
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

    m_parser->parseCommand("clear");
    nextId = 1;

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
    sf::View oldView = target.getView();
    sf::View rangeView = createRangeView();
    target.setView(rangeView);

    setClipping(target, rangeView, true);

    float width = std::abs(x2_range - x1_range);
    if (width == 0.0f) width = 1.0f;
    float scaleFactor = width / static_cast<float>(target.getSize().x);

    bool currentlyShowing = (isShowingSingle || showAllFlag) && (showClock.getElapsedTime().asSeconds() <= 0.5f);

    for (const auto& s : shapes)
    {
        drawShape(target, s, scaleFactor, currentlyShowing);
    }

    setClipping(target, rangeView, false);
    target.setView(oldView);
}

void Scene::infoObj()
{
    for(const auto& s : shapes)
    {
        ImGui::Button(s->toString().c_str());

        if (ImGui::IsItemClicked(ImGuiMouseButton_Left)) {
            showObj(s->getId());
        }

        if (ImGui::IsItemClicked(ImGuiMouseButton_Right)) {
            ImGui::OpenPopup("ContextMenu");
        }

        //open menu with options
        if (ImGui::BeginPopup("ContextMenu")) {
            if (ImGui::MenuItem("Delete")) {
                deleteObj((s->getId()));
            }

            ImGui::EndPopup();
        }
    }
       // ImGui::Text((s->toString()).data());
}

// === EXTENDED COMMANDS
void Scene::resizeObj(int id, float x, float y)
{
    for(auto& s : shapes)
    {
        if(s->getId() == id)
        {
            s->resize(x, y);
            break;
        }
    }    
}
void Scene::resizeAll(float x, float y)
{
    for(auto& s : shapes)
        s->resize(x, y);
}
void Scene::zoom(float x1, float y1, float x2, float y2)
{

}
void Scene::unzoom()
{

}
void Scene::colorObj(int id, sf::Color color)
{
    for(auto& s : shapes)
    {
        if(s->getId() == id)
        {
            s->setColor(color);
            break;
        }
    }
}
void Scene::colorAll(sf::Color color)
{
    for(auto& s : shapes)
        s->setColor(color);
}
void Scene::textureObj(int id, const std::string& file)
{
    for(auto& s : shapes)
    {
        if(s->getId() == id)
        {
            s->setFillTexture(file);
            break;
        }
    }
}
void Scene::textureAll(const std::string& file)
{
    for(auto& s : shapes)
        s->setFillTexture(file);   
}
void Scene::outlineObj(int id, float w)
{
    for(auto& s : shapes)
    {
        if(s->getId() == id)
        {
            s->setOutlineWidth(w);
            break;
        }
    }
}
void Scene::outlineAll(float w)
{
    for(auto& s : shapes)
        s->setOutlineWidth(w);    
}

void Scene::validateBounds(float minX_shape, float minY_shape, float maxX_shape, float maxY_shape) const
{
    float minX = std::min(x1_range, x2_range);
    float maxX = std::max(x1_range, x2_range);
    float minY = std::min(y1_range, y2_range);
    float maxY = std::max(y1_range, y2_range);

    if(minX_shape < minX || maxX_shape > maxX ||
       minY_shape < minY || maxY_shape > maxY)
    {
        throw std::out_of_range("Shape is outside range boundaries.");
    }
}

sf::View Scene::createRangeView() const
{
    float width = x2_range - x1_range;
    float height = y2_range - y1_range;
    if (width == 0.0f) width = 1.0f;
    if (height == 0.0f) height = 1.0f;

    sf::View view;
    view.setCenter(sf::Vector2f(x1_range + width / 2.0f, y1_range + height / 2.0f));
    view.setSize(sf::Vector2f(width, -height));
    return view;
}

void Scene::setClipping(sf::RenderTarget& target, const sf::View& view, bool enable) const
{
    auto* window = dynamic_cast<sf::RenderWindow*>(&target);
    if (!window) return;

    if (!enable)
    {
        glDisable(GL_SCISSOR_TEST);
        return;
    }

    float minX = std::min(x1_range, x2_range);
    float maxX = std::max(x1_range, x2_range);
    float minY = std::min(y1_range, y2_range);
    float maxY = std::max(y1_range, y2_range);

    sf::Vector2u winSize = window->getSize();
    
    sf::Vector2i p1 = target.mapCoordsToPixel(sf::Vector2f(minX, minY), view);
    sf::Vector2i p2 = target.mapCoordsToPixel(sf::Vector2f(maxX, maxY), view);

    int left = static_cast<int>(std::min(p1.x, p2.x));
    int bottom = static_cast<int>(std::min(p1.y, p2.y));
    int wPx = static_cast<int>(std::abs(p2.x - p1.x));
    int hPx = static_cast<int>(std::abs(p2.y - p1.y));

    glEnable(GL_SCISSOR_TEST);
    glScissor(left, winSize.y - (bottom + hPx), wPx, hPx);
}

void Scene::drawShape(sf::RenderTarget& target, const std::unique_ptr<Shape>& shape, float scaleFactor, bool currentlyShowing) const
{
    float minX = std::min(x1_range, x2_range);
    float maxX = std::max(x1_range, x2_range);
    float minY = std::min(y1_range, y2_range);
    float maxY = std::max(y1_range, y2_range);

    if (!shape->intersects(minX, minY, maxX, maxY))
        return;

    bool shouldHighlight = currentlyShowing && (showAllFlag || shape->getId() == highlightedId);
    float baseOutline = shape->getOutlineWidth();

    shape->setOutlineWidth(shouldHighlight ? (baseOutline + 3.0f) * scaleFactor : baseOutline * scaleFactor);
    shape->draw(target);
    shape->setOutlineWidth(baseOutline);
}