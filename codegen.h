//
// Created by Youssef Abdelaal on 04/08/2025.
//

#ifndef CODEGEN_H
#define CODEGEN_H

#include <string>
#include "llvm/IR/Value.h"
#include "llvm/IR/Function.h"
#include "ast.h"

llvm::Value* codegen(const Exp& exp);
llvm::Function* createTopLevelWrapper(const Exp& exp, const std::string& name);

#endif //CODEGEN_H
