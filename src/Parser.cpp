#include "Parser.h"
#include <iostream>
#include <sstream> // used for tokenizing

// constructor - later

bool Parser::parseCommand(const std::string& input)
{
    if(input.empty())
        return false;
    
    std::vector<std::string> tokens = tokenize(input);
    if(tokens.empty())
        return false;
    
    std::string commandName = tokens[0];
    if(commandName == "range")
    {
        handleRange(tokens);
    }
    else if(commandName == "background")
    {
        handleBackground(tokens);
    }
    else if(commandName == "line")
    {
        handleLine(tokens);
    }
    else if(commandName == "rectangle")
    {
        handleRectangle(tokens);
    }
    else if(commandName == "circle")
    {
        handleCircle(tokens);
    }
    else if(commandName == "ellipse")
    {
        handleEllipse(tokens);
    }
    else if(commandName == "arc")
    {
        handleArc(tokens);
    }
    else if(commandName == "fill")
    {
        handleFill(tokens);
    }
    else if(commandName == "delete")
    {
        handleDelete(tokens);
    }
    else if(commandName == "move")
    {
        handleMove(tokens);
    }
    else if(commandName == "rotate")
    {
        handleRotate(tokens);
    }
    else if(commandName == "show")
    {
        handleShow(tokens);
    }
    else if(commandName == "clear")
    {
        handleClear(tokens);
    }
    else if(commandName == "write")
    {
        handleWrite(tokens);
    }
    else if(commandName == "read")
    {
        handleRead(tokens);
    }
    else if(commandName == "save")
    {
        handleSave(tokens);
    }
    else
    {
        std::cerr << "Unknown command" << commandName << std::endl;
        return false;
    }

    return true;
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

