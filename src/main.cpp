#include "MainWindow.h"
#include "Parser.h"
#include "Shape.h"

#include <SFML/Graphics.hpp>
#include <imgui-SFML.h>
#include <imgui.h>

int main()
{
    Scene scene;
    MainWindow window(scene);
    window.Start();
    return 0;
}