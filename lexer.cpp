//
// Created by Youssef Abdelaal on 03/08/2025.
//

#include "lexer.h"
#include <cctype>
#include <cstdio>

std::string IdentifierStr;
double NumVal;

int gettok() {
    static int LastChar = ' ';

    // Skip whitespace
    while (isspace(LastChar))
        LastChar = getchar();

    // Identifier: [a-zA-Z][a-zA-Z0-9]*
    if (isalpha(LastChar)) {
        IdentifierStr = LastChar;
        while (isalnum((LastChar = getchar())))
            IdentifierStr += LastChar;

        if (IdentifierStr == "def") return TOK_DEF;
        if (IdentifierStr == "extern") return TOK_EXTERN;
        return TOK_IDENTIFIER;
    }

    // Number: [0-9.]+
    if (isdigit(LastChar) || LastChar == '.') {
        std::string NumStr;
        do {
            NumStr += LastChar;
            LastChar = getchar();
        } while (isdigit(LastChar) || LastChar == '.');

        NumVal = strtod(NumStr.c_str(), nullptr);
        return TOK_NUMBER;
    }

    // Comment until end of line
    if (LastChar == '#') {
        do {
            LastChar = getchar();
        } while (LastChar != EOF && LastChar != '\n' && LastChar != '\r');

        if (LastChar != EOF)
            return gettok();
    }

    // EOF
    if (LastChar == EOF)
        return TOK_EOF;

    // Otherwise return the character as its ASCII code
    int ThisChar = LastChar;
    LastChar = getchar();
    return ThisChar;
}
