#include "MainWindow.h"
#include <iostream>

MainWindow::MainWindow(Scene& s, Parser& p) : vf_x(1), vf_y(1), vf_scene(s), vf_parser(p)
{
    window = sf::RenderWindow(sf::VideoMode({1800u, 900u}), "CMake SFML Project");
    window.setFramerateLimit(144);
    if (!ImGui::SFML::Init(window))
        std::cerr << "Nie udalo sie otworzyc okna";
}

void MainWindow::Draw()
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
                static_cast<float>(size.x) - panelWidth,
                menuHeight
            )
        );

        ImGui::SetNextWindowSize(
            ImVec2(panelWidth, static_cast<float>(size.y)-300)
        );

        ImGui::Begin(
            "Objects",
            nullptr,
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoResize
        );

        // printing info about objects
        vf_scene.infoObj();

        ImGui::End();

        //float contentHeight = ImGui::GetWindowHeight()
        //    - ImGui::GetStyle().WindowPadding.y * 2
        //    - ImGui::GetFrameHeightWithSpacing();

        //float toolsHeight = ImGui::GetTextLineHeightWithSpacing() * 17;

        //moving curosor so tolls list is on down part 
        //ImGui::SetCursorPosY(contentHeight - toolsHeight);

        
        ImGui::SetNextWindowPos(
            ImVec2(
                static_cast<float>(size.x) - panelWidth,
                static_cast<float>(size.y)-300
            )
        );

        ImGui::SetNextWindowSize(
            ImVec2(panelWidth, 300.0)
        );

        ImGui::Begin(
            "Tools",
            nullptr,
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoResize
        );

        ImGui::Separator();
        ImGui::Text("Tools list");
        ImGui::Separator();

        ImGui::Text("range");
        ImGui::Text("background");
        ImGui::Text("line");
        ImGui::Text("rectangle");
        ImGui::Text("circle");
        ImGui::Text("ellipse");
        ImGui::Text("arc");

        ImGui::Separator();

        ImGui::Text("fill");
        ImGui::Text("delete");
        ImGui::Text("move");
        ImGui::Text("rotate");
        ImGui::Text("show");
        ImGui::Text("clear");
        ImGui::Text("resize");
        ImGui::Text("color");
        ImGui::Text("texture");
        ImGui::Text("outline");

        ImGui::Separator();

        ImGui::Text("zoom");
        ImGui::Text("unzoom");

        ImGui::Separator();

        ImGui::Text("write");
        ImGui::Text("read");
        ImGui::Text("save");

        ImGui::End();

    const ImVec2 displaySize = ImGui::GetIO().DisplaySize;
    const float barHeight = 60.0f;

    ImGui::SetNextWindowPos(
        ImVec2(0, displaySize.y - barHeight)
    );
    ImGui::SetNextWindowSize(
        ImVec2(displaySize.x - panelWidth, barHeight)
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

    static char inputText[256] = "";

    // if user clicks enter
    if (ImGui::InputText(
            "##Input",
            inputText,
            sizeof(inputText),
            ImGuiInputTextFlags_EnterReturnsTrue))
    {
        vf_parser.parseCommand(inputText); //Sends to parser given command
        inputText[0] = '\0'; // change input to empty
    }

    //displaying created gui
    window.display();
    window.clear(vf_scene.getBackgroundColor());
    ImGui::End();
}

void MainWindow::Start()
{
    // loop in which program works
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

        vf_scene.draw(window); //drawing picture saved on scene
        Draw(); // drawing app GUI

        ImGui::SFML::Render(window);
    }

    ImGui::SFML::Shutdown();
}