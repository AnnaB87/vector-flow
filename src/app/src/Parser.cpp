#include "Parser.h"
#include "Scene.h"
#include <iostream>
#include <sstream> // used for tokenizing

Parser::Parser(Scene& sceneInstance) : scene(sceneInstance) {
    registerCommands();
}

// new commands
// - resize id x y -> zmiana rozmiaru (względem środka obiektu) przez factor 
// - zoom x1 y1 x2 y2 -> powiększenie wybranego obszaru
// - unzoom -> powrót do pierwotnego rozmiaru (taki jak range) z zachowaniem elementów
// - color id c -> zmiana koloru obrysu (wypełnienia nie, bo to już jest w fill)
// - texture id file -> wypełnienie wzorem graficznym
// - outline id w -> zmiana grubości obrysu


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
    // extended commands
    commandMap["resize"] = [this](const std::vector<std::string>& args) { handleResize(args); };
    commandMap["zoom"] = [this](const std::vector<std::string>& args) { handleZoom(args); };
    commandMap["unzoom"] = [this](const std::vector<std::string>& args) { handleUnzoom(args); };
    commandMap["color"] = [this](const std::vector<std::string>& args) { handleColor(args); };
    commandMap["texture"] = [this](const std::vector<std::string>& args) { handleTexture(args); };
    commandMap["outline"] = [this](const std::vector<std::string>& args) { handleOutline(args); };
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

            // commands that are not written to history
            if (commandName != "clear" &&
                commandName != "write" &&
                commandName != "read"  &&
                commandName != "save"  &&
                commandName != "show"  &&
                commandName != "zoom"  &&
                commandName != "unzoom")
            {
                std::ostringstream oss;
                for (size_t i = 0; i < tokens.size(); ++i) 
                {
                    if (i > 0) 
                        oss << " ";
                    oss << tokens[i];
                }
                scene.recordCommand(oss.str());
            }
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
    
    float x1 = parseNumber(args[1]);
    float y1 = parseNumber(args[2]);
    float x2 = parseNumber(args[3]);
    float y2 = parseNumber(args[4]);

    scene.setRange(x1, y1, x2, y2);

}
void Parser::handleBackground(const std::vector<std::string>& args)
{
    if(args.size() != 2)
        throw std::invalid_argument("Command *background* requires 1 arg: c.");
    
    sf::Color c = parseHexColor(args[1]);
    
    scene.setBackground(c);
}
void Parser::handleLine(const std::vector<std::string>& args)
{
    if(args.size() != 6)
        throw std::invalid_argument("Command *line* requires 5 args: x1, y1, x2, y2, c.");
    
    float x1 = parseNumber(args[1]);
    float y1 = parseNumber(args[2]);
    float x2 = parseNumber(args[3]);
    float y2 = parseNumber(args[4]);
    sf::Color c = parseHexColor(args[5]);
    
    scene.addLine(x1, y1, x2, y2, c);
}
void Parser::handleRectangle(const std::vector<std::string>& args)
{
    if(args.size() != 6)
        throw std::invalid_argument("Command *rectangle* requires 5 args: x1, y1, x2, y2, c.");
    
    float x1 = parseNumber(args[1]);
    float y1 = parseNumber(args[2]);
    float x2 = parseNumber(args[3]);
    float y2 = parseNumber(args[4]);
    sf::Color c = parseHexColor(args[5]);
    
    scene.addRectangle(x1, y1, x2, y2, c);
}
void Parser::handleCircle(const std::vector<std::string>& args)
{
    if(args.size() != 5)
        throw std::invalid_argument("Command *circle* requires 4 args: x, y, r, c.");
    
    float x = parseNumber(args[1]);
    float y = parseNumber(args[2]);
    float r = parseNumber(args[3]);
    sf::Color c = parseHexColor(args[4]);
    
    scene.addCircle(x, y, r, c);
}
void Parser::handleEllipse(const std::vector<std::string>& args)
{
    if(args.size() != 6)
        throw std::invalid_argument("Command *ellipse* requires 5 args: x, y, rx, ry, c.");
    
    float x = parseNumber(args[1]);
    float y = parseNumber(args[2]);
    float rx = parseNumber(args[3]);
    float ry = parseNumber(args[4]);
    sf::Color c = parseHexColor(args[5]);
    
    scene.addEllipse(x, y, rx, ry, c);
}
void Parser::handleArc(const std::vector<std::string>& args)
{
    if(args.size() != 8)
        throw std::invalid_argument("Command *arc* requires 6 args: x, y, rx, ry, b, e, c.");
    
    float x = parseNumber(args[1]);
    float y = parseNumber(args[2]);
    float rx = parseNumber(args[3]);
    float ry = parseNumber(args[4]);
    float b = parseNumber(args[5]);
    float e = parseNumber(args[6]);
    sf::Color c = parseHexColor(args[7]);
    
    scene.addArc(x, y, rx, ry, b, e, c);
}
void Parser::handleFill(const std::vector<std::string>& args)
{
    if(args.size() != 3)
        throw std::invalid_argument("Command *fill* requires 2 args: id, c.");

    sf::Color c = parseHexColor(args[2]);
    if(isAllKeyword(args[1]))
    {
        scene.fillAll(c);
    }
    else
    {
        int id = static_cast<int>(parseNumber(args[1]));
        scene.fillObj(id, c);
    }
}
void Parser::handleDelete(const std::vector<std::string>& args)
{
    if(args.size() != 2)
        throw std::invalid_argument("Command *delete* requires 1 arg: id.");
    
    if(isAllKeyword(args[1]))
    {
        scene.deleteAll();
    }
    else
    {
        int id = static_cast<int>(parseNumber(args[1]));
        scene.deleteObj(id);
    }
}
void Parser::handleMove(const std::vector<std::string>& args)
{
    if(args.size() != 4)
        throw std::invalid_argument("Command *move* requires 3 args: id, x, y.");
    
    float x = parseNumber(args[2]);
    float y = parseNumber(args[3]);
    if(isAllKeyword(args[1]))
    {
        scene.moveAll(x, y);
    }
    else
    {
        int id = static_cast<int>(parseNumber(args[1]));
        scene.moveObj(id, x, y);
    }
}
void Parser::handleRotate(const std::vector<std::string>& args)
{
    if(args.size() != 5)
        throw std::invalid_argument("Command *rotate* requires 4 args: id, x, y, a.");
    
    float x = parseNumber(args[2]);
    float y = parseNumber(args[3]);
    float a = parseNumber(args[4]);
    if(isAllKeyword(args[1]))
    {
        scene.rotateAll(x, y, a);
    }
    else
    {
        int id = static_cast<int>(parseNumber(args[1]));
        scene.rotateObj(id, x, y, a);
    }
}
void Parser::handleShow(const std::vector<std::string>& args)
{
    if(args.size() != 2)
        throw std::invalid_argument("Command *show* requires 1 arg: id.");
    
    if(isAllKeyword(args[1]))
    {
        scene.showAll();
    }
    else
    {
        int id = static_cast<int>(parseNumber(args[1]));
        scene.showObj(id);
    }
}
void Parser::handleClear(const std::vector<std::string>& args)
{
    if(args.size() != 1)
        throw std::invalid_argument("Command *clear* requires 0 arg.");
    
    scene.clear();
}
void Parser::handleWrite(const std::vector<std::string>& args)
{
    if(args.size() != 2)
        throw std::invalid_argument("Command *write* requires 1 args: file.");
    
    std::string file = args[1];
    
    scene.write(file);
}
void Parser::handleRead(const std::vector<std::string>& args)
{
    if(args.size() != 2)
        throw std::invalid_argument("Command *read* requires 1 args: file.");
    
    std::string file = args[1];
    
    scene.read(file);
}
void Parser::handleSave(const std::vector<std::string>& args)
{
    if(args.size() != 4)
        throw std::invalid_argument("Command *save* requires 3 args: w, h, file.");
    
    unsigned int w = static_cast<unsigned int>(parseNumber(args[1]));
    unsigned int h = static_cast<unsigned int>(parseNumber(args[2]));
    std::string file = args[3];
    
    scene.save(w, h, file);
}

// === EXTENTED COMMANDS
void Parser::handleResize(const std::vector<std::string>& args)
{
    if(args.size() != 4)
        throw std::invalid_argument("Command *resize* requires 3 args: id, x, y.");
    
    float x = parseNumber(args[2]);
    float y = parseNumber(args[3]);
    if(isAllKeyword(args[1]))
    {
        scene.resizeAll(x, y);
    }
    else
    {
        int id = static_cast<int>(parseNumber(args[1]));
        scene.resizeObj(id, x, y);
    }
}
void Parser::handleZoom(const std::vector<std::string>& args)
{
    if(args.size() != 5)
        throw std::invalid_argument("Command *zoom* requires 4 args: x1, y1, x2, y2.");
    
    float x1 = parseNumber(args[1]);
    float y1 = parseNumber(args[2]);
    float x2 = parseNumber(args[3]);
    float y2 = parseNumber(args[4]);

    scene.zoom(x1, y1, x2, y2);
}
void Parser::handleUnzoom(const std::vector<std::string>& args)
{
    if(args.size() != 1)
        throw std::invalid_argument("Command *unzoom* requires 0 args.");
    
    scene.unzoom();
}
void Parser::handleColor(const std::vector<std::string>& args)
{
    if(args.size() != 3)
        throw std::invalid_argument("Command *color* requires 2 args: id, c.");
    
    sf::Color c = parseHexColor(args[2]);
    if(isAllKeyword(args[1]))
    {
        scene.colorAll(c);
    }
    else
    {
        int id = static_cast<int>(parseNumber(args[1]));
        scene.colorObj(id, c);
    }
}
void Parser::handleTexture(const std::vector<std::string>& args)
{
    if(args.size() != 3)
        throw std::invalid_argument("Command *texture* requires 2 args: id, file.");
    
    std::string file = args[2];
    if(isAllKeyword(args[1]))
    {
        scene.textureAll(file);
    }
    else
    {
        int id = static_cast<int>(parseNumber(args[1]));
        scene.textureObj(id, file);
    }
}
void Parser::handleOutline(const std::vector<std::string>& args)
{
    if(args.size() != 3)
        throw std::invalid_argument("Command *outline* requires 3 args: id, w.");
    
    float w = parseNumber(args[2]);
    if(isAllKeyword(args[1]))
    {
        scene.outlineAll(w);
    }
    else
    {
        int id = static_cast<int>(parseNumber(args[1]));
        scene.outlineObj(id, w);
    }
}

// === HELPERS ===
float Parser::parseNumber(const std::string& str)
{
    std::stringstream ss(str);
    float val;
    ss >> val;
    if (ss.fail() || !ss.eof()) {
        throw std::invalid_argument("invalid number format");
    }
    return val;
}

sf::Color Parser::parseHexColor(const std::string& str)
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

    sf::Color color((result >> 16) & 0xFF, (result >> 8) & 0xFF, result & 0xFF);

    return color;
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

