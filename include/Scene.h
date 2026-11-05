#ifndef SCENE_H
#define SCENE_H
#include <vector>
#include <SFML/Graphics.hpp>

#include "Shape.h"

class Scene
{
    public:
        Scene();

        void setRange(double x1, double y1, double x2, double y2);
        void setBackground(sf::Color color);

        // creating shapes
        void addLine(double x1, double y1, double x2, double y2, sf::Color color);
        void addRectangle(double x1, double y1, double x2, double y2, sf::Color color);
        void addCircle(double x, double y, double r, sf::Color color);
        void addEllipse(double x, double y, double rx, double ry, sf::Color color);
        void addArc(double x, double y, double rx, double ry, double b, double e, sf::Color color);

        // changing shapes
        void fillObj(int id, sf::Color color);
        void fillAll(sf::Color color);
        void deleteObj(int id);
        void deleteAll();
        void moveObj(int id, double x, double y);
        void moveAll(double x, double y);
        void rotateObj(int id, double x, double y, double a);
        void rotateAll(double x, double y, double a);
        void showObj(int id);
        void showAll();

        void clear();

        // files
        void write(const std::string& file);
        void read(const std::string& file);
        void save(unsigned int w, unsigned int h, const std::string& file);

        void draw(sf::RenderTarget& target) const;

    private:
        std::vector<std::unique_ptr<Shape>> shapes;
        double x1_range, x2_range, y1_range, y2_range;
        sf::Color backgroundColor;
        int nextId; // unique ids
};

#endif // SCENE_H