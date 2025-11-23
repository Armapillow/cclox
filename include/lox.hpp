#pragma once

#include <filesystem>

static bool hadError = false;
class Lox {
    static void run(std::string &source);
    static void report(int line, std::string where, std::string message);
    static void runPrompt(void);
    static void runFile(std::filesystem::path filePath);

public:
    static void error(int line, std::string message);
    static void main(int argc, char **argv);
};
