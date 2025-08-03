#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Module.h"

int main() {
    llvm::LLVMContext context;
    llvm::Module module("test", context);
    return 0;
}