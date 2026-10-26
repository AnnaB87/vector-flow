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
    float menuHeight=0;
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
        menuHeight = ImGui::GetWindowHeight(); 
        ImGui::EndMainMenuBar();
    }

    //tools on the right
    const float panelWidth = 250.0f;
        const auto size = window.getSize();

        ImGui::SetNextWindowPos(
            ImVec2(
                0.0f,
                menuHeight
            )
        );

        ImGui::SetNextWindowSize(
            ImVec2(panelWidth, static_cast<float>(size.y))
        );

        ImGui::Begin(
            "Tools",
            nullptr,
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoResize
        );

        ImGui::Text("Editor Tools");
        ImGui::Separator();

        if (ImGui::Button("Select"))
        {
            // Select tool logic
        }

        ImGui::End();

        static char inputText[256] = "";

    const ImVec2 displaySize = ImGui::GetIO().DisplaySize;
    const float barHeight = 60.0f;

    // command line
    ImGui::SetNextWindowPos(
        ImVec2(panelWidth, displaySize.y - barHeight)
    );

    ImGui::SetNextWindowSize(
        ImVec2(displaySize.x- panelWidth, barHeight)
    );

    ImGui::Begin(
        "Input Bar",
        nullptr,
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoScrollbar
    );
    ImGui::SetNextItemWidth(-1.0f);

    if (ImGui::InputText(
            "##Input",
            inputText,
            sizeof(inputText),
            ImGuiInputTextFlags_EnterReturnsTrue))
    {
        // The user pressed Enter.
        // Process inputText here.

        inputText[0] = '\0';
    }

    ImGui::End();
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