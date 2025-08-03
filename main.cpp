#include "parser.h"

int main() {
    // Setup operator precedence
    BinopPrecedence['<'] = 10;
    BinopPrecedence['+'] = 20;
    BinopPrecedence['-'] = 20;
    BinopPrecedence['*'] = 40;

    fprintf(stderr, "ready> ");
    getNextToken();

    while (true) {
        fprintf(stderr, "ready> ");
        auto Expr = ParseExpression();
        if (!Expr)
            getNextToken();  // Skip error
        else
            fprintf(stderr, "Parsed an expression.\n");
    }
}