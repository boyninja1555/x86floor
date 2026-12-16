#pragma once

#include "lexer.hpp"

struct variable_t
{
    std::size_t offset;
    std::size_t bytes;
};

enum class ParserTarget
{
    x86_32,
    x86_64,
};

class Parser
{
public:
    std::string output;
    std::string error;
    unsigned int row, col;

    Parser(std::vector<Token> &tokens);

    ~Parser();

    bool Parse(ParserTarget target);

private:
    std::vector<Token> &tokens;

    bool in_floor;
    bool in_declaration;
};
