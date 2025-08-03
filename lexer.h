//
// Created by Youssef Abdelaal on 03/08/2025.
//

#ifndef KALEIDOSCOPE_LEXER_H
#define KALEIDOSCOPE_LEXER_H

#include <string>

enum Token {
    TOK_EOF = -1,

    TOK_DEF = -2,
    TOK_EXTERN = -3,

    TOK_IDENTIFIER = -4,
    TOK_NUMBER = -5,
};

extern std::string IdentifierStr;  // Filled in if TOK_IDENTIFIER
extern double NumVal;              // Filled in if TOK_NUMBER

int gettok();  // Reads next token from input

#endif // KALEIDOSCOPE_LEXER_H
