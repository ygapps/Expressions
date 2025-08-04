//
// Created by Youssef Abdelaal on 04/08/2025.
//

#include "context.h"

llvm::LLVMContext TheContext;
llvm::IRBuilder<> Builder(TheContext);
std::unique_ptr<llvm::Module> TheModule = std::make_unique<llvm::Module>("ExpressionJIT", TheContext);