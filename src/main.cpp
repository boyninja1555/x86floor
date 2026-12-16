#include <fstream>
#include <sstream>
#include <iostream>
#include "parser.hpp"

int main(int argc, const char *argv[])
{
    if (argc < 3 || argc > 4)
    {
        std::cerr << argv[0] << " <input.86f> <output.asm> [-32/-64]" << std::endl;
        return EXIT_FAILURE;
    }

    const char *input = argv[1];
    const char *output = argv[2];

    auto target = ParserTarget::x86_64;
    if (argc == 4)
    {
        std::string target_str = argv[3];
        if (target_str == "-32")
            target = ParserTarget::x86_32;
        else if (target_str == "-64")
            ;
        else
        {
            std::cerr << "Valid targets are: -32 -64 (not " << target_str << " dumbass)" << std::endl;
            return EXIT_FAILURE;
        }
    }

    std::string source;
    {
        std::ifstream file(input, std::ios::binary);
        if (!file)
        {
            perror("ifstream");
            return EXIT_FAILURE;
        }

        std::ostringstream stream;
        stream << file.rdbuf();
        source = stream.str();
    }

    Lexer lexer(source);
    if (!lexer.Tokenize())
    {
        std::cerr << '(' << lexer.row << ':' << lexer.col << ") " << lexer.error << std::endl;
        return EXIT_FAILURE;
    }

    Parser parser(lexer.tokens);
    if (!parser.Parse(target))
    {
        std::cerr << '(' << parser.row << ':' << parser.col << ") " << parser.error << std::endl;
        return EXIT_FAILURE;
    }

    {
        std::ofstream file(output, std::ios::binary);
        if (!file)
        {
            perror("ofstream");
            return EXIT_FAILURE;
        }

        file << parser.output;
    }

    std::cout << input << " -> " << output << std::endl;
    return EXIT_SUCCESS;
}
