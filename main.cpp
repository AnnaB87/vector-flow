#include "MainWindow.h"
#include "Parser.h"
#include "Shape.h"

#include <SFML/Graphics.hpp>
#include <imgui-SFML.h>
#include <imgui.h>

int main()
{
    Scene scene;

    Parser parser(scene);
    scene.setParser(&parser);

    MainWindow window(scene, parser);
    window.Start();
    return 0;
}