#ifndef SCENE_H
#define SCENE_H
#include <vector>
#include <SFML/Graphics.hpp>

#include "Shape.h"
class Parser;

//class containg list of drawn object 
//editing, creating and drawing shapes
class Scene
{
    public:
        Scene();

        // setters
        void setParser(Parser* parser){m_parser = parser;}
        void setRange(float x1, float y1, float x2, float y2);
        void setBackground(sf::Color color);

        // creating shapes
        void addLine(float x1, float y1, float x2, float y2, sf::Color color);
        void addRectangle(float x1, float y1, float x2, float y2, sf::Color color);
        void addCircle(float x, float y, float r, sf::Color color);
        void addEllipse(float x, float y, float rx, float ry, sf::Color color);
        void addArc(float x, float y, float rx, float ry, float b, float e, sf::Color color);

        // editing shapes
        void fillObj(int id, sf::Color color);
        void fillAll(sf::Color color);
        void deleteObj(int id);
        void deleteAll();
        void moveObj(int id, float x, float y);
        void moveAll(float x, float y);
        void rotateObj(int id, float x, float y, float a);
        void rotateAll(float x, float y, float a);

        // showing objects, lacks time 
        void showObj(int id);
        void showAll();

        // delete all object saved on vector
        void clear();

        // files
        void write(const std::string& file); // not finished
        void read(const std::string& file);  // reads commends
        void save(unsigned int w, unsigned int h, const std::string& file); 

        //drawing and writing info about objects
        void draw(sf::RenderTarget& target) const;
        // write inside GUI information about all objects
        void infoObj();

        // records each command that user have written
        void recordCommand(const std::string& cmd);

        //getters
        sf::Color getBackgroundColor() const {return backgroundColor;}
        const std::vector<std::string>& getCommandHistory() const { return commandHistory; }

        // extended commands
        void resizeObj(int id, float x, float y);
        void resizeAll(float x, float y);
        void zoom(float x1, float y1, float x2, float y2);
        void unzoom();
        void colorObj(int id, sf::Color color);
        void colorAll(sf::Color color);
        void textureObj(int id, const std::string& file);
        void textureAll(const std::string& file);
        void outlineObj(int id, float w);
        void outlineAll(float w);

    private:
        std::vector<std::string> commandHistory;
        std::vector<std::unique_ptr<Shape>> shapes; // list of all shapes
        float x1_range, x2_range, y1_range, y2_range;
        sf::Color backgroundColor; 
        int nextId; // unique ids
        Parser* m_parser = nullptr;

        // for method show()
        int highlightedId = -1;
        sf::Clock showClock;
        bool isShowingSingle = false;
        bool showAllFlag = false;

        void validateBounds(float minX_shape, float minY_shape, float maxX_shape, float maxY_shape) const;
        sf::View createRangeView() const;
        sf::View createRangeBoundsView() const;
        void drawShape(sf::RenderTarget& target, const std::unique_ptr<Shape>& shape, 
                   float scaleFactor, bool currentlyShowing) const;

        // zoom state (view only, does not change drawing range)
        bool isZoomed = false;
        float zoom_x1 = 0.0f;
        float zoom_y1 = 0.0f;
        float zoom_x2 = 1.0f;
        float zoom_y2 = 1.0f;
};

#endif // SCENE_H