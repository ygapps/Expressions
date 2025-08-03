//
// Created by Youssef Abdelaal on 04/08/2025.
//

#ifndef PARSER_H
#define PARSER_H

#include <memory>
#include <map>
#include "ast.h"

std::unique_ptr<ExprAST> ParseExpression();
int getNextToken();
extern std::map<char, int> BinopPrecedence;

#endif //PARSER_H
