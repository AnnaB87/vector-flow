#include "MainWindow.h"
#include <iostream>

MainWindow::MainWindow() : vf_x(1), vf_y(1)
{
    window = sf::RenderWindow(sf::VideoMode({1800u, 900u}), "CMake SFML Project");
    window.setFramerateLimit(144);
    if (!ImGui::SFML::Init(window))
        std::cerr << "Nie udalo sie otworzyc okna";
}

void MainWindow::Draw() const
{
    // drawing menu
    if (ImGui::BeginMainMenuBar())
    {
        if(ImGui::BeginMenu("file")) 
        {
            if (ImGui::MenuItem("open")) {}
            if (ImGui::MenuItem("save")) {}
            if (ImGui::MenuItem("save as")) {}
            if (ImGui::MenuItem("new")) {}
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Info"))
        {
            if (ImGui::MenuItem("about")) {}
            ImGui::EndMenu();
        }
        ImGui::EndMainMenuBar();
    }
}

void MainWindow::Start()
{
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            ImGui::SFML::ProcessEvent(window, *event);

            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }
        ImGui::SFML::Update(window, clock.restart());

        Draw();

        window.clear();
        ImGui::SFML::Render(window);
        window.display();
    }

    ImGui::SFML::Shutdown();
}