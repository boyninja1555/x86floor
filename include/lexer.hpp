#pragma once

#include <vector>
#include <string>
#include <variant>

struct Token
{
    enum class Type
    {
        Assembly,
        FloorEnter,
        FloorExit,
        Equals,
        Identifier,
        Reference,

        LiteralString,
        LiteralChar,
    } type;
    std::variant<std::monostate, std::string, char> value;
    unsigned int row, col;
};

class Lexer
{
public:
    std::vector<Token> tokens;
    std::string error;
    unsigned int row, col;

    Lexer(std::string &source);

    ~Lexer();

    bool Tokenize();

private:
    std::string &source;

    std::string temp;
    bool in_reference;
    bool in_floor;
    bool in_string;
    bool in_char;

    bool FlushTemp();
};
