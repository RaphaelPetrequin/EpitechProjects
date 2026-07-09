# Technical Documentation

This section provides an overview of the internal architecture and implementation
of the **GLaDOS** language and runtime. Each page documents a core subsystem,
from parsing and compilation to execution and binary formats.

## Modules

- **[CodingStyle](/EN/Technical-documentation/CodingStyle)**
How the code inside GLaDOS should be implemented.

- **[Binary](/EN/Technical-documentation/Binary)**  
  GLaDOS binary formats (`.owo` and `.gbc`), including file layout, instruction
  encoding, serialization, versioning, and disassembly.

- **[Compilation](/FR/Documentation-technique/Compilation)**  
  End-to-end compilation pipeline: source parsing, AST generation, bytecode
  compilation, linking, VM execution, and native code generation.

- **[Compiler](/EN/Technical-documentation/Compiler)**  
  Compiler internals: expression and statement lowering, instruction generation,
  error handling, and design trade-offs.

- **[VM](/EN/Technical-documentation/VM)**  
  Stack-based execution model, instruction set, runtime behavior, error handling,
  and performance considerations.

- **[Memory](/EN/Technical-documentation/Memory)**  
  Manual memory management model (`mawwoc` / `fwee`), heap structure, runtime
  safety checks, and VM integration.

- **[Security](/EN/Technical-documentation/Security)**
Security model of GLaDOS: runtime safety checks, error isolation, comparisons  
with other languages, known limitations, and future hardening plans.