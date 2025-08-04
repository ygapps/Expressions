//
// Created by Youssef Abdelaal on 04/08/2025.
//

#ifndef AST_H
#define AST_H

#include <string>
#include <memory>

enum class ExpType {
    NUMBER,
    STRING,
    SYMBOL,
    BINARY,
};

struct Exp {
    ExpType type;

    int number;
    std::string string;
    std::string op;
    std::shared_ptr<Exp> left;
    std::shared_ptr<Exp> right;

    Exp() : type(ExpType::NUMBER), number(0) {
    }

    Exp(int number) : type(ExpType::NUMBER), number(number) {
    }

    Exp(const std::string &s) {
        if (!s.empty() && s[0] == '"') {
            type = ExpType::STRING;
            string = s.substr(1, s.size() - 2);
        } else {
            type = ExpType::SYMBOL;
            string = s;
        }
    }

    Exp(const std::string &op, std::shared_ptr<Exp> lhs, std::shared_ptr<Exp> rhs)
        : type(ExpType::BINARY), op(op), left(lhs), right(rhs) {
    }
};

#endif //AST_H
