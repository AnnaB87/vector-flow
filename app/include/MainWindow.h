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

//MainWinodw of the app
class MainWindow
{
    public:
    //Constructor needing refernce to Scene, and refernce to Parser
    //Parser needs to have refernces to the same object of Scene class
    MainWindow(Scene& s, Parser& p);

    //whole program loop
    void Start();

    private:
    //size of window (base 1 x 1)
    double vf_x;
    double vf_y;

    //drawing whole app
    void Draw();

    //app window and clock
    sf::RenderWindow window;
    sf::Clock clock;

    //refernces to object of classes given in constructor
    Scene& vf_scene;
    Parser& vf_parser;
};

#endif //MAINWINDOW_H
