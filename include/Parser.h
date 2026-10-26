#ifndef PARSER_H
#define PARSER_H
#include <string>
#include <vector>
#include <map>
#include <functional>

class Scene; // foward declaration - class that is responsible for objects and scene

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

        // helpers
        double parseNumber(const std::string& str);
        unsigned int parseHexColor(const std::string& str);
        bool isAllKeyword(const std::string& str);
        std::vector<std::string> tokenize(const std::string& str);
};

#endif //PARSER_H