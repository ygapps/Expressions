# Arithmetic Expression Compiler

An arithmetic expression language with a JIT compiler and REPL, powered by LLVM and C++.

- Expression parsing with infix notation
- Abstract Syntax Tree (AST) construction
- LLVM IR code generation
- Runtime execution via LLVM ORC JIT
- Interactive REPL

---

### Prerequisties

- C++17+
- LLVM 14 (installed via MacPorts, Homebrew, or system)
- Make 3.15+
- A parser generator like `syntax-cli` (for BNF grammar parsing)


### Build

```
cmake . && make 
```



### Usage

```
$ ./Expression
Expression> 3 + 4 * (2 - 1)
=> 7
Expression> 10 - 3
=> 7
Expression> 10 + 20
=> 30
Expression> (10 * 20) + (1 + 2) * 2
=> 206