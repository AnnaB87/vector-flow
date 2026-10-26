#include "Parser.h"
#include <iostream>
#include <sstream> // used for tokenizing

Parser::Parser(Scene& sceneInstance) : scene(sceneInstance) {
    registerCommands();
}

void Parser::registerCommands()
{
    commandMap["range"] = [this](const std::vector<std::string>& args) { handleRange(args); };
    commandMap["background"] = [this](const std::vector<std::string>& args) { handleBackground(args); };
    commandMap["line"] = [this](const std::vector<std::string>& args) { handleLine(args); };
    commandMap["rectangle"] = [this](const std::vector<std::string>& args) { handleRectangle(args); };
    commandMap["circle"] = [this](const std::vector<std::string>& args) { handleCircle(args); };
    commandMap["ellipse"] = [this](const std::vector<std::string>& args) { handleEllipse(args); };
    commandMap["arc"] = [this](const std::vector<std::string>& args) { handleArc(args); };
    commandMap["fill"] = [this](const std::vector<std::string>& args) { handleFill(args); };
    commandMap["delete"] = [this](const std::vector<std::string>& args) { handleDelete(args); };
    commandMap["move"] = [this](const std::vector<std::string>& args) { handleMove(args); };
    commandMap["rotate"] = [this](const std::vector<std::string>& args) { handleRotate(args); };
    commandMap["show"] = [this](const std::vector<std::string>& args) { handleShow(args); };
    commandMap["clear"] = [this](const std::vector<std::string>& args) { handleClear(args); };
    commandMap["write"] = [this](const std::vector<std::string>& args) { handleWrite(args); };
    commandMap["read"] = [this](const std::vector<std::string>& args) { handleRead(args); };
    commandMap["save"] = [this](const std::vector<std::string>& args) { handleSave(args); };
}

bool Parser::parseCommand(const std::string& input)
{
    if(input.empty())
        return false;
    
    std::vector<std::string> tokens = tokenize(input);
    if(tokens.empty())
        return false;
    
    std::string commandName = tokens[0];
    auto it = commandMap.find(commandName);
    if(it != commandMap.end())
    {
        try
        {
            it->second(tokens);
            return true;
        }
        catch(const std::exception& e)
        {
            std::cerr << "Problem while using commend: " << commandName << std::endl;
            return false;
        }
    }
    else
    {
        std::cerr << "Unknown command" << commandName << std::endl;
        return false;
    }
}

// === HANDLERS ===
void Parser::handleRange(const std::vector<std::string>& args)
{
    // checking if number of args is correct
    // args[0] is a command name
    if(args.size() != 5)
        throw std::invalid_argument("Command *range* requires 4 args: x1, y1, x2, y2.");
    
    double x1 = parseNumber(args[1]);
    double y1 = parseNumber(args[2]);
    double x2 = parseNumber(args[3]);
    double y2 = parseNumber(args[4]);

    // handed over to Scene
    // example:
    // scene.setRange(x1, y1, x2, y2);

}

// === HELPERS ===
double Parser::parseNumber(const std::string& str)
{
    std::stringstream ss(str);
    double val;
    ss >> val;
    if (ss.fail() || !ss.eof()) {
        throw std::invalid_argument("invalid number format");
    }
    return val;
}

unsigned int Parser::parseHexColor(const std::string& str)
{
    std::string clean = str;
    if(!clean.empty() && clean[0] == '#')
        clean.erase(0,1);

    unsigned int result = 0;
    std::stringstream ss(clean);
    ss >> std::hex >> result;

    if (ss.fail() || !ss.eof()) {
        throw std::invalid_argument("invalid hex color format");
    }

    return result;
}

bool Parser::isAllKeyword(const std::string& str)
{
    return (str == "all");
}

std::vector<std::string> Parser::tokenize(const std::string& str)
{
    std::vector<std::string> tokens;
    std::stringstream ss(str);
    std::string token;
    
    while(ss >> token) // idiotooporne - can be more than one space between tokens
    {
        tokens.push_back(token);
    }

    return tokens;
}

