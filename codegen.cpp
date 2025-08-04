//
// Created by Youssef Abdelaal on 04/08/2025.
//

#include "codegen.h"
#include "context.h"
#include "llvm/IR/Verifier.h"
#include "llvm/IR/Constants.h"

llvm::Value* codegen(const Exp& exp) {
    if (exp.type == ExpType::NUMBER) {
        return llvm::ConstantInt::get(TheContext, llvm::APInt(32, exp.number));
    }

    if (exp.type == ExpType::BINARY) {
        llvm::Value* L = codegen(*exp.left);
        llvm::Value* R = codegen(*exp.right);
        if (!L || !R) return nullptr;

        if (exp.op == "+") return Builder.CreateAdd(L, R, "addtmp");
        if (exp.op == "-") return Builder.CreateSub(L, R, "subtmp");
        if (exp.op == "*") return Builder.CreateMul(L, R, "multmp");
        if (exp.op == "/") return Builder.CreateSDiv(L, R, "divtmp");
    }

    llvm::errs() << "Unsupported expression type.\n";
    return nullptr;
}

llvm::Function* createTopLevelWrapper(const Exp& expr, const std::string& name) {
    llvm::FunctionType* funcType = llvm::FunctionType::get(llvm::Type::getInt32Ty(TheContext), false);
    llvm::Function* func = llvm::Function::Create(funcType, llvm::Function::ExternalLinkage, name, TheModule.get());

    llvm::BasicBlock* BB = llvm::BasicBlock::Create(TheContext, "entry", func);
    Builder.SetInsertPoint(BB);

    if (llvm::Value* retVal = codegen(expr)) {
        Builder.CreateRet(retVal);
        verifyFunction(*func);
        return func;
    }

    func->eraseFromParent();
    return nullptr;
}