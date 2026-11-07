#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <vector>
#include <stdexcept>

#include <SFML/Graphics.hpp>
#include <imgui-SFML.h>
#include <imgui.h>

#include "Scene.h"
#include "Parser.h"
#include "Shape.h"

class MainWindow
{
    public:
    MainWindow(Scene& s, Parser& p);

    //whole program loop
    void Start();
    //void addShape(Shape&);
    void Range(double x, double y);


    private:
    //size of window (base 1 x 1)
    double vf_x;
    double vf_y;
    //std::vector<Shape&> vf_shapes;

    //drawing whole app
    void Draw();

    sf::RenderWindow window;
    sf::Clock clock;

    Scene& vf_scene;
    Parser& vf_parser;
};

#endif //MAINWINDOW_H
