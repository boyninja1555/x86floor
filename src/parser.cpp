#include "parser.hpp"
#include <flat_map>

#ifdef defined(_WIN32) || defined(__APPLE__)
	#include <ranges>
#endif

Parser::Parser(std::vector<Token> &tokens) : tokens(tokens) {}
Parser::~Parser() {}

bool Parser::Parse(ParserTarget target)
{
    output.clear();
    error.clear();
    in_floor = false, in_declaration = false;

    std::flat_map<std::string, variable_t> variables;
    std::size_t varbytes;
    for (const Token &token : tokens)
    {
        row = token.row, col = token.col;

        if (in_floor)
        {
            if (token.type == Token::Type::FloorExit)
            {
                if (in_declaration)
                {
                    error = "ended floor syntax while expecting a variable name";
                    return false;
                }

                in_floor = false;
                continue;
            }

            if (in_declaration)
            {
                if (token.type != Token::Type::Identifier)
                {
                    error = "missing/invalid variable name (must be a valid identifier)";
                    return false;
                }

                auto varname = std::string(std::get<std::string>(token.value));
                if (variables.contains(varname))
                {
                    error = "variable '" + varname + "' is already declared";
                    return false;
                }

                for (auto [varname, variable] : variables)
                    variable.offset += varbytes;
                variables.try_emplace(varname, variable_t{0, varbytes});

                switch (target)
                {
                case ParserTarget::x86_32:
                {
                    output += "\nsub esp, " + std::to_string(varbytes) + "  ;(x86floor) " + varname + '\n';
                    break;
                }

                case ParserTarget::x86_64:
                {
                    output += "\nsub rsp, " + std::to_string(varbytes) + "  ;(x86floor) " + varname + '\n';
                    break;
                }
                }

                in_declaration = false;
                continue;
            }

            if (token.type == Token::Type::Identifier)
            {
                auto statement_type = std::get<std::string>(token.value);

                if (statement_type == "clean")
                {
                    for (const auto &[varname, variable] : variables | std::views::reverse)
                        switch (target)
                        {
                        case ParserTarget::x86_32:
                        {
                            output += "\nadd esp, " + std::to_string(variable.bytes) + "  ;(x86floor) clean: " + varname + '\n';
                            break;
                        }

                        case ParserTarget::x86_64:
                        {
                            output += "\nadd rsp, " + std::to_string(variable.bytes) + "  ;(x86floor) clean: " + varname + '\n';
                            break;
                        }
                        }
                    variables.clear();
                    continue;
                }

                if (statement_type == "ptr")
                    switch (target)
                    {
                    case ParserTarget::x86_32:
                        varbytes = 4;
                        break;
                    case ParserTarget::x86_64:
                        varbytes = 8;
                        break;
                    }
                else if (statement_type == "byte")
                    varbytes = 1;
                else if (statement_type == "word")
                    varbytes = 2;
                else if (statement_type == "dword")
                    varbytes = 4;
                else if (statement_type == "qword")
                    varbytes = 8;
                else
                {
                    error = "unsupported data type '" + statement_type + '\'';
                    return false;
                }

                in_declaration = true;
                continue;
            }

            continue;
        }

        if (token.type == Token::Type::FloorEnter)
        {
            in_floor = true;
            continue;
        }

        if (token.type == Token::Type::Assembly)
        {
            output += std::get<std::string>(token.value);
            continue;
        }

        if (token.type == Token::Type::Reference)
        {
            auto varname = std::get<std::string>(token.value);
            if (!variables.contains(varname))
            {
                error = "undefined variable '" + varname + '\'';
                return false;
            }

            variable_t &variable = variables.at(varname);
            output += (variable.bytes == 1 ? "byte" : (variable.bytes == 2 ? "word" : (variable.bytes == 4 ? "dword" : (variable.bytes == 8 ? "qword" : "???"))));

            switch (target)
            {
            case ParserTarget::x86_32:
            {
                output += " [esp - " + std::to_string(variable.offset) + ']';
                break;
            }

            case ParserTarget::x86_64:
            {
                output += " [rsp - " + std::to_string(variable.offset) + ']';
                break;
            }
            }

            continue;
        }
    }

    return true;
}
