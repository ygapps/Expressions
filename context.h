//
// Created by Youssef Abdelaal on 04/08/2025.
//

#ifndef CONTEXT_H
#define CONTEXT_H

#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Module.h"
#include <memory>

extern llvm::LLVMContext TheContext;
extern llvm::IRBuilder<> Builder;
extern std::unique_ptr<llvm::Module> TheModule;

#endif //CONTEXT_H
