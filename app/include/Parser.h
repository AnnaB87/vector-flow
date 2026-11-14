#ifndef PARSER_H
#define PARSER_H
#include <string>
#include <vector>
#include <map>
#include <functional>
#include <SFML/Graphics.hpp>
class Scene;

class Parser
{
    public:
        explicit Parser(Scene& sceneInstance);
        // main method - takes the raw text and parse it
        bool parseCommand(const std::string& input);

    private:
        Scene& scene;

        std::map<std::string, std::function<void(const std::vector<std::string>&)>> commandMap;

        void registerCommands();

        // handlers
        void handleRange(const std::vector<std::string>& args);
        void handleBackground(const std::vector<std::string>& args);
        void handleLine(const std::vector<std::string>& args);
        void handleRectangle(const std::vector<std::string>& args);
        void handleCircle(const std::vector<std::string>& args);
        void handleEllipse(const std::vector<std::string>& args);
        void handleArc(const std::vector<std::string>& args);
        void handleFill(const std::vector<std::string>& args);
        void handleDelete(const std::vector<std::string>& args);
        void handleMove(const std::vector<std::string>& args);
        void handleRotate(const std::vector<std::string>& args);
        void handleShow(const std::vector<std::string>& args);
        void handleClear(const std::vector<std::string>& args);
        void handleWrite(const std::vector<std::string>& args);
        void handleRead(const std::vector<std::string>& args);
        void handleSave(const std::vector<std::string>& args);

        // extended commanda
        void handleResize(const std::vector<std::string>& args);
        void handleZoom(const std::vector<std::string>& args);
        void handleUnzoom(const std::vector<std::string>& args);
        void handleColor(const std::vector<std::string>& args);
        void handleTexture(const std::vector<std::string>& args);
        void handleOutline(const std::vector<std::string>& args);

        // helpers
        float parseNumber(const std::string& str);
        sf::Color parseHexColor(const std::string& str);
        bool isAllKeyword(const std::string& str);
        std::vector<std::string> tokenize(const std::string& str);
};

#endif //PARSER_H