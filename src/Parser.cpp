#include "Parser.h"
#include <iostream>
#include <sstream>
// #include <vector> // vs code has problems...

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