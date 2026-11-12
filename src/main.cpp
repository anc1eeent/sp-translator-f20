/*
/*
 * Course project: System Programming
 * Topic:   Development of a translator for the F20 programming language
 * Module:  main.cpp - entry point, command-line handling
 * Author:  Ivan Fedorchuk, group KI-301
 * Created: 2026-11-12
 */
#include <iostream>
#include <string>

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::cout << "Usage: f20 <file.f20> [--lex-only]\n";
        return 1;
    }

    std::string inputFile = argv[1];
    std::cout << "F20 translator. Input file: " << inputFile << "\n";
    return 0;
}