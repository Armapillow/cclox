#include <lox/scanner.hpp>
#include <lox.hpp>

#include <iostream>
#include <vector>
#include <fstream>

#include <cstdlib>

void Lox::error(int line, std::string message)
{
    report(line, "", message);
}

void Lox::report(int line, std::string where, std::string message)
{
    std::cerr << "[line " << line << "] Error" << where
              << ": " << message << std::endl;
}

void Lox::runFile(std::filesystem::path filePath)
{
    std::vector<char> bytes;

    std::ifstream in(std::move(filePath));
    in.seekg(0, std::ios::end);
    unsigned size = in.tellg();
    in.seekg(0, std::ios::beg);

    bytes.resize(size);
    // TODO: error handling
    in.read(bytes.data(), size);

    std::string temp = std::string(bytes.begin(), bytes.end());
    run(temp);
    if (hadError) ::exit(65);
    
}
void Lox::runPrompt(void)
{
    std::string input;

    while (true) {
        std::cout << "> ";
        getline(std::cin, input);
        if (input == "") break;

        run(input);
        hadError = false;
    }
}

void Lox::run(std::string &source)
{
    Scanner scanner = Scanner(source);
    std::vector<Token> tokens  = scanner.scanTokens();

    for (Token tok : tokens)
        std::cout << tok << "\n";
}

void Lox::main(int argc, char **argv)
{
    if (argc > 2) {
        std::cout << "Usage: cclox [script]\n";
        ::exit(64);
    } else if (argc == 2) {
        runFile(argv[1]);
    } else {
        runPrompt();
    }
}

