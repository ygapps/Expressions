#include <iostream>
#include <string>

#include "llvm/Support/TargetSelect.h"
#include "llvm/Support/Error.h"
#include "llvm/ExecutionEngine/Orc/LLJIT.h"
#include "llvm/ExecutionEngine/Orc/ThreadSafeModule.h"

#include "context.h"
#include "codegen.h"
#include "ExpressionParser.h"

int main() {
    // Initialize LLVM JIT infrastructure
    llvm::InitializeNativeTarget();
    llvm::InitializeNativeTargetAsmPrinter();
    llvm::InitializeNativeTargetAsmParser();

    auto JIT = llvm::orc::LLJITBuilder().create();
    if (!JIT) {
        llvm::logAllUnhandledErrors(JIT.takeError(), llvm::errs(), "JIT init error: ");
        return 1;
    }

    auto &TheJIT = *JIT;

    std::string line;
    syntax::ExpressionParser parser;

    while (true) {
        std::cout << "Expression> ";
        if (!std::getline(std::cin, line)) break;

        // Ignore empty lines
        if (line.empty()) continue;

        // Parse user input
        Exp expr;
        try {
            expr = parser.parse(line);
        } catch (const std::exception &e) {
            std::cerr << "Parse error: " << e.what() << std::endl;
            continue;
        }

        // Reset module for each line
        TheModule = std::make_unique<llvm::Module>("ExpressionREPL", TheContext);

        static int anonCount = 0;
        std::string funcName = "__anon_expr_" + std::to_string(anonCount++);
        llvm::Function *f = createTopLevelWrapper(expr, funcName);
        if (!f) {
            std::cerr << "Codegen failed.\n";
            continue;
        }

        // Wrap and add module to JIT
        auto TSM = llvm::orc::ThreadSafeModule(std::move(TheModule), std::make_unique<llvm::LLVMContext>());
        if (auto err = TheJIT->addIRModule(std::move(TSM))) {
            llvm::logAllUnhandledErrors(std::move(err), llvm::errs(), "JIT add error: ");
            continue;
        }

        // Lookup and execute
        auto Sym = TheJIT->lookup(funcName);
        if (!Sym) {
            llvm::logAllUnhandledErrors(Sym.takeError(), llvm::errs(), "JIT lookup error: ");
            continue;
        }

        int32_t (*FP)() = (int32_t (*)()) (intptr_t) Sym->getAddress();
        std::cout << "=> " << FP() << std::endl;
    }
}
