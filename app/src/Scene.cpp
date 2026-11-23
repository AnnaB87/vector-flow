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
    validateBounds(std::min(x1,x2), std::min(y1,y2), std::max(x1,x2), std::max(y1,y2));
    shapes.push_back(std::make_unique<Line>(nextId++, sf::Vector2f(x1, y1), sf::Vector2f(x2, y2), color));
}

void Scene::addRectangle(float x1, float y1, float x2, float y2, sf::Color color)
{
    validateBounds(std::min(x1,x2), std::min(y1,y2), std::max(x1,x2), std::max(y1,y2));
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
            s->rotateAround(x, y, a);
            break;
        }
    }
}

void Scene::rotateAll(float x, float y, float a)
{
    for(auto& s : shapes)
        s->rotateAround(x, y, a);   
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
    nextId = 1;
    isZoomed = false;
    commandHistory.clear();
}

// files
void Scene::write(const std::string& file)
{
    std::ofstream outFile(file);
    if (!outFile.is_open()) {
        std::cerr << "Cannot open file to write: " << file << std::endl;
        return;
    }

    outFile << "range " << x1_range << " " << y1_range << " " << x2_range << " " << y2_range << "\n";

    std::stringstream ssBg;
    ssBg << std::hex << std::setfill('0')
         << std::setw(2) << static_cast<int>(backgroundColor.r)
         << std::setw(2) << static_cast<int>(backgroundColor.g)
         << std::setw(2) << static_cast<int>(backgroundColor.b);
    outFile << "background " << ssBg.str() << "\n";

    for (const auto& cmd : commandHistory) {
        outFile << cmd << "\n";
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

    clear();

    std::string line;
    while (std::getline(inFile, line)) {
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
    sf::Vector2u targetSize = target.getSize();
    if (targetSize.x == 0 || targetSize.y == 0)
        return;

    sf::RenderTexture rangeClipTexture;
    if (!rangeClipTexture.resize(targetSize))
    {
        sf::View oldView = target.getView();
        target.setView(createRangeView());

        float width = std::abs(x2_range - x1_range);
        if (width == 0.0f) width = 1.0f;
        float scaleFactor = width / static_cast<float>(targetSize.x);
        bool currentlyShowing = (isShowingSingle || showAllFlag) && (showClock.getElapsedTime().asSeconds() <= 0.5f);

        for (const auto& s : shapes)
            drawShape(target, s, scaleFactor, currentlyShowing);

        target.setView(oldView);
        return;
    }

    rangeClipTexture.clear(sf::Color::Transparent);
    rangeClipTexture.setView(createRangeBoundsView());

    float width = std::abs(x2_range - x1_range);
    if (width == 0.0f) width = 1.0f;
    float scaleFactor = width / static_cast<float>(targetSize.x);
    bool currentlyShowing = (isShowingSingle || showAllFlag) && (showClock.getElapsedTime().asSeconds() <= 0.5f);

    for (const auto& s : shapes)
    {
        drawShape(rangeClipTexture, s, scaleFactor, currentlyShowing);
    }
    rangeClipTexture.display();

    sf::View oldView = target.getView();
    sf::View userView = createRangeView();
    target.setView(userView);

    sf::Sprite clippedSprite(rangeClipTexture.getTexture());
    sf::Vector2f topLeft = userView.getCenter() - sf::Vector2f(userView.getSize().x / 2.f, std::abs(userView.getSize().y) / 2.f);
    sf::View fullRangeView = createRangeBoundsView();
    sf::Vector2f fullCenter = fullRangeView.getCenter();
    sf::Vector2f fullSize = fullRangeView.getSize();

    clippedSprite.setPosition({
        fullCenter.x - std::abs(fullSize.x) / 2.f,
        fullCenter.y - std::abs(fullSize.y) / 2.f
    });
    clippedSprite.setScale({
        std::abs(fullSize.x) / static_cast<float>(targetSize.x),
        std::abs(fullSize.y) / static_cast<float>(targetSize.y)
    });

    target.draw(clippedSprite);
    target.setView(oldView);
}

void Scene::infoObj()
{
    int deleteId = -1;

for (const auto& s : shapes)
{
    ImGui::PushID(s->getId());

    ImGui::Button(s->toString().c_str());

    if (ImGui::IsItemClicked(ImGuiMouseButton_Left))
        showObj(s->getId());

    if (ImGui::IsItemClicked(ImGuiMouseButton_Right))
        ImGui::OpenPopup("ContextMenu");

    if (ImGui::BeginPopup("ContextMenu"))
    {
        if (ImGui::MenuItem("Delete"))
            deleteId = s->getId();

        ImGui::EndPopup();
    }

    ImGui::PopID();
}

if (deleteId != -1)
    deleteObj(deleteId);
}

void Scene::recordCommand(const std::string& cmd)
{
    if (!cmd.empty())
        commandHistory.push_back(cmd);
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
    if (x1 == x2 || y1 == y2) {
        std::cerr << "Invalid zoom area: zero width or height." << std::endl;
        return;
    }

    zoom_x1 = x1;
    zoom_y1 = y1;
    zoom_x2 = x2;
    zoom_y2 = y2;
    isZoomed = true;
}
void Scene::unzoom()
{
    isZoomed = false;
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
    float vx1 = isZoomed ? zoom_x1 : x1_range;
    float vy1 = isZoomed ? zoom_y1 : y1_range;
    float vx2 = isZoomed ? zoom_x2 : x2_range;
    float vy2 = isZoomed ? zoom_y2 : y2_range;

    float width = vx2 - vx1;
    float height = vy2 - vy1;
    if (width == 0.0f) width = 1.0f;
    if (height == 0.0f) height = 1.0f;

    sf::View view;
    view.setCenter(sf::Vector2f(vx1 + width / 2.0f, vy1 + height / 2.0f));
    view.setSize(sf::Vector2f(width, -height));
    return view;
}

sf::View Scene::createRangeBoundsView() const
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

void Scene::drawShape(sf::RenderTarget& target, const std::unique_ptr<Shape>& shape, float scaleFactor, bool currentlyShowing) const
{
    bool shouldHighlight = currentlyShowing && (showAllFlag || shape->getId() == highlightedId);
    float baseOutline = shape->getOutlineWidth();

    shape->setOutlineWidth(shouldHighlight ? (baseOutline + 3.0f) * scaleFactor : baseOutline * scaleFactor);
    shape->draw(target);
    shape->setOutlineWidth(baseOutline);
}