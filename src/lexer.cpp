#include "lexer.hpp"

Lexer::Lexer(std::string &source) : source(source) {}
Lexer::~Lexer() {}

bool Lexer::Tokenize()
{
    tokens.clear();
    error.clear();
    temp.clear();
    row = 1, col = 1;
    in_reference = false, in_floor = false, in_string = false, in_char = false;

    for (std::size_t i = 0; i < source.length(); i++, col++)
    {
        char c = source.at(i);

        if (c == '\r')
            continue;

        if (c == '\n')
        {
            col = 1;
            row++;
        }

        if (in_floor)
        {
            if (in_string)
            {
                if (c == '"')
                {
                    tokens.push_back(Token{Token::Type::LiteralString, std::string(temp), row, col});
                    temp.clear();
                    in_string = false;
                    continue;
                }

                temp.push_back(c);
                continue;
            }

            if (in_char)
            {
                if (c == '\'')
                {
                    tokens.push_back(Token{Token::Type::LiteralChar, temp.at(0), row, col});
                    temp.clear();
                    in_char = false;
                    continue;
                }

                if (!temp.empty())
                {
                    error = "chars must terminate after one character";
                    return false;
                }

                temp.push_back(c);
                continue;
            }

            if (c == '}')
            {
                if (!FlushTemp())
                    return false;
                tokens.push_back(Token{Token::Type::FloorExit, std::monostate(), row, col});
                in_floor = false;
                continue;
            }

            if (c == '\n' || c == ' ' || c == '\t')
            {
                if (!FlushTemp())
                    return false;
                continue;
            }

            if (c == '=')
            {
                if (!FlushTemp())
                    return false;
                tokens.push_back(Token{Token::Type::Equals, std::monostate(), row, col});
                continue;
            }

            if (c == '"')
            {
                if (!FlushTemp())
                    return false;
                in_string = true;
                continue;
            }

            if (c == '\'')
            {
                if (!FlushTemp())
                    return false;
                in_char = true;
                continue;
            }

            temp.push_back(c);
            continue;
        }

        if (c == '\n' || c == ' ' || c == '\t' || c == ',')
            if (!FlushTemp())
                return false;

        if (c == '{')
        {
            if (!FlushTemp())
                return false;
            tokens.push_back(Token{Token::Type::FloorEnter, std::monostate(), row, col});
            in_floor = true;
            continue;
        }

        if (c == '~')
        {
            if (!FlushTemp())
                return false;
            in_reference = true;
            continue;
        }

        temp.push_back(c);
    }

    return FlushTemp();
}

bool Lexer::FlushTemp()
{
    if (!temp.empty())
    {
        if (in_floor)
        {
            if (in_string)
            {
                error = "strings cannot span multiple lines and must terminate at somewhere in the program";
                return false;
            }

            if (in_char)
            {
                error = "chars cannot span multiple lines and must terminate after one character";
                return false;
            }

            tokens.push_back(Token{Token::Type::Identifier, std::string(temp), row, col});
        }
        else
        {
            if (in_reference)
            {
                tokens.push_back(Token{Token::Type::Reference, std::string(temp), row, col});
                in_reference = false;
            }
            else
                tokens.push_back(Token{Token::Type::Assembly, std::string(temp), row, col});
        }

        temp.clear();
    }

    return true;
}
