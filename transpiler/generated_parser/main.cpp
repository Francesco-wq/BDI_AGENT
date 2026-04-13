#include <iostream>
#include <fstream>
#include <string>

#include "antlr4-runtime.h"
#include "generated_parser/AslGrammarLexer.h"
#include "generated_parser/AslGrammarParser.h"

using namespace antlr4;

void processFile(const std::string& filepath) {
    std::cout << "--- Inizio analisi del file: " << filepath << " ---" << std::endl;

    std::ifstream stream(filepath);
    if (!stream.is_open()) {
        std::cerr << "Errore: Impossibile aprire il file '" << filepath << "'" << std::endl;
        return;
    }
    ANTLRInputStream input(stream);
    AslGrammarLexer lexer(&input);
    CommonTokenStream tokens(&lexer);
    AslGrammarParser parser(&tokens);
    AslGrammarParser::ProgContext* tree = parser.prog();
    std::cout << "Albero Sintattico (formato LISP):" << std::endl;
    std::cout << tree->toStringTree(&parser, true) << std::endl;
    std::cout << "--------------------------------------------------------\n" << std::endl;
}

int main(int argc, const char* argv[]) {
    if (argc < 2) {
        std::cerr << "Uso: " << argv[0] << " <file1> [<file2> ...]" << std::endl;
        std::cerr << "Prova ad avviare passando uno o più file da parsare." << std::endl;
        return 1;
    }

    for (int i = 1; i < argc; ++i) {
        std::ifstream check(argv[i]);
        if (!check.good()) {
            std::cerr << "Errore: il file '" << argv[i] << "' non esiste o non è accessibile. Esecuzione interrotta." << std::endl;
            return 1;
        }
        check.close();
    }

    for (int i = 1; i < argc; ++i) {
        std::string filepath = argv[i];
        processFile(filepath);
    }

    return 0;
}
