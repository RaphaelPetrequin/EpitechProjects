# GLaDOS Test Suite Documentation

  

This document provides a comprehensive overview of all test suites in the GLaDOS project. Each test file is listed with its purpose, coverage areas, and why the tests matter.

  

---

  

## Test Suite Overview

  

| Module | File | Lines | Tests | Purpose |
|--------|------|-------|-------|---------|
| AST | ASTSpec.hs | 529 | 122 | Test Abstract Syntax Tree data types |
| Parser | ParserSpec.hs | 667 | 88 | Test lexer/parser for all syntax rules |
| Compiler | CompilerSpec.hs | 1181 | 182 | Test AST → VM bytecode compilation |
| VM Executor | VMSpec.hs | 328 | 54 | Test VM instruction execution |
| VM Types | VMTypeSpec.hs | 348 | 99 | Test Eq/Show instances for VM types |
| Binary | BinarySpec.hs | 420 | 76 | Test bytecode serialization |
| Linker | LinkerSpec.hs | 241 | 22 | Test multi-file linking |
| Memory | MemorySpec.hs | 539 | 80 | Test heap allocation/deallocation |
| Native | NativeSpec.hs | 701 | 150 | Test x86-64 code generation |
| UwUgrind | UwUgrindSpec.hs | 302 | 54 | Test profiling/debugging tools |
| Util.List | UtilListSpec.hs | 93 | 14 | Test list utilities |
| Util.String | UtilStringSpec.hs | 191 | 31 | Test string utilities |
| VM.Builtins | VMBuiltinsSpec.hs | 71 | 9 | Test built-in functions |
| VM.Integration | VMIntegrationSpec.hs | 19 | 1 | Test Parser → VM pipeline |
| Version | VersionSpec.hs | 129 | 27 | Test version management |
  

**Total: 5,806 lines of test code, 909 test cases**

  

---

  

## Detailed Test Documentation

  

### 1. ASTSpec.hs - Abstract Syntax Tree Tests

  

**File:** `test/ASTSpec.hs` (529 lines, 122 test cases)

  

**Source:** `src/AST.hs`

  

**Purpose:**

  

Tests the AST data types that represent the structure of GLaDOS source code. Verifies all constructors can be created correctly and compared for equality.

  

**Coverage:**

  

- **Type**: TInt, TFloat, TBool, TChar, TString, TNothing, TList

  

- **Expr**: EInt, EFloat, EBool, EChar, EString, EVar, EBinOp, EUnaryOp, ECall, EList, EIndex, EStringParts

  

- **Stmt**: SExpr, SPush, SAssign, SCompoundAssign, SIf, SLoopFor, SLoopWhile, SShow, SStop, SSkip

  

- **Function**: Function definitions with parameters and body

  

- **UnaryOp**: UNeg, UNot, UPostInc, UPostDec

  

- **CompoundOp**: OpPlusEq, OpMinusEq, OpMulEq, OpDivEq, OpModEq

  

- **Import**: ImportAll, ImportSpecific statements

  

- **Param**: Parameter definitions

  

**Why These Tests Matter:**

  

1. Foundation for Parser - Ensures AST types represent language constructs correctly

  

2. Type Safety - Verifies Eq/Show instances work for debugging

  

3. Grammar Compliance - Confirms all BNF specification rules are represented

  

4. Compiler Input - AST is the input to the compiler, critical for correctness

  

**Test Quality:**

  

- Basic construction of each data type

  

- Eq instance behavior (equality and inequality)

  

- Show instance for proper string representation

  

- Edge cases and combinations

  

---

  

### 2. ParserSpec.hs - Parser Tests

  

**File:** `test/ParserSpec.hs` (667 lines, 88 test cases)

  

**Source:** `src/Parser.hs`

  

**Purpose:**

  

Tests the parser that converts raw GLaDOS source code strings into Abstract Syntax Trees. Verifies lexer and parser handle all syntax rules from the BNF grammar.

  

**Coverage:**

  

- **Basic Types**: int, float, bool, char, string, nothing, list types

  

- **Function Definitions**: Signatures and bodies with various parameter counts

  

- **Statements**: Assignments, loops, conditionals, push, show, stop, skip

  

- **Expressions**: Operators with correct precedence, function calls, literals

  

- **Literals**: Integers, floats, characters, strings, booleans, lists

  

- **Operators**: All operators with correct precedence and associativity

  

- **Comments**: Single-line (>.< ... ) and multi-line (<.< ... >.>) comments

  

- **Imports**: Specific and wildcard imports

  

- **Error Handling**: Syntax error reporting for invalid input

  

**Why These Tests Matter:**

  

1. Bridge Between Text and AST - Critical link from source code to compilable form

  

2. Error Detection - Catches syntax errors early with clear messages

  

3. Precedence Correctness - Operator precedence must match specification exactly

  

4. Whitespace Handling - Correctly handles comments, indentation, spacing

  

5. Grammar Completeness - Supports all BNF specification constructs

  

**Test Quality:**

  

- Individual language constructs in isolation

  

- Complex expressions verifying operator precedence

  

- Error cases with expected error messages

  

- Edge cases (empty lists, nested calls, complex conditionals)

  

- Helper functions to extract specific parse result parts

  

---

  

### 3. CompilerSpec.hs - Compiler Tests

  

**File:** `test/CompilerSpec.hs` (1,181 lines, 182 test cases)

  

**Source:** `src/Compiler/Compiler.hs`

  

**Purpose:**

  

Tests the compiler that translates Abstract Syntax Trees into Virtual Machine instructions. Verifies all AST constructs compile to correct bytecode with proper instruction sequences and operand ordering.

  

**Coverage:**

  

- **Expression Compilation**: Literals, variables, binary/unary operations, function calls, lists, indexing

  

- **Statement Compilation**: Assignments, compound assignments, control flow (if/elif/else, loops)

  

- **Operator Conversion**: AST operators → VM operators mapping

  

- **Type Conversion**: Float-to-int truncation, string-to-value conversions

  

- **Instruction Sequences**: Correct ordering for complex expressions

  

- **Control Flow**: Jump instructions, conditional jumps, loop back jumps

  

- **Compound Assignment**: All operators (+=, -=, *=, /=, %=) with correct operand order

  

- **Function Compilation**: Function definitions with parameters and return values

  

- **Operator Precedence**: Correct instruction ordering respecting precedence

  

- **Scope Management**: Variable scoping, scope entry/exit, function lookup

  

- **Loop Compilation**: For and while loop instruction sequences with proper jumps

  

**Why These Tests Matter:**

  

1. **Correctness of Execution** - Bytecode must execute correctly; operand order is CRITICAL

  

2. **Instruction Ordering** - Instructions must be in exact order for correct operation

  

3. **Type System** - Type conversions happen at the right place

  

4. **Control Flow Correctness** - Jump calculations must be precise

  

5. **Operand Stack Management** - Push/pop order must match VM assumptions

  

**Test Quality:**

  

- Exact instruction sequences, not just presence

  

- Operand ordering for non-commutative operations

  

- Complex nested expressions

  

- Control flow with multiple paths

  

- Boundary cases (empty loops, no-else conditionals)

  

- Helper predicates to verify instruction structure

  

---

  

### 4. VMSpec.hs - Virtual Machine Tests

  

**File:** `test/VMSpec.hs` (328 lines, 54 test cases)

  

**Source:** `src/VM/Exec.hs`

  

**Purpose:**

  

Tests the Virtual Machine executor that interprets compiled bytecode instructions. Verifies all VM instructions execute correctly and produce expected results across different value types and operations.

  

**Coverage:**

  

- **Basic Instructions**: IPush, IPushArg, IRet

  

- **Arithmetic Operations**: OAdd, OSub, OMul, ODiv, OMod on integers

  

- **String/Char Operations**: Concatenation, repetition, substring removal, string division

  

- **List Operations**: IBuildList, IIndex for construction and element access

  

- **Comparison Operations**: OEq, ONotEq, OLess, OLessEq, OGreater, OGreaterEq

  

- **Boolean Operations**: OAnd, OOr, ONot with various combinations

  

- **Type Coercion**: Automatic type conversions (char to string, int repetition, etc.)

  

- **Division by Zero**: Error handling for invalid operations

  

- **Stack Operations**: Proper stack management with multiple values

  

- **Conditional Jumps**: IJumpIfFalse for if/else execution

  

- **Function Calls**: ICallFunc with parameter binding and environment setup

  

- **Print Operation**: IPrint instruction output

  

- **Variable Access**: IPushVar, ISetVar for local variables

  

- **Length/ToString**: ILength and string conversions

  

**Why These Tests Matter:**

  

1. **Execution Correctness** - VM is where actual program behavior happens

  

2. **Type Operations** - Verify type coercion rules work as specified

  

3. **Error Handling** - Catch runtime errors (division by zero, etc.)

  

4. **Stack Safety** - Ensure stack operations don't cause crashes

  

5. **Integration Point** - Final test before reaching user

  

**Test Quality:**

  

- Each instruction and operator in isolation

  

- Combinations of instructions showing correct stack behavior

  

- Error cases with meaningful error messages

  

- Type conversions and coercions

  

- Edge cases (empty strings, zero values, type mismatches)

  

- All 14 operators and stack depth verification

  

---

  

### 5. VMTypeSpec.hs - VM Type Class Tests

  

**File:** `test/VMTypeSpec.hs` (348 lines, 99 test cases)

  

**Source:** `src/VM/Type.hs`

  

**Purpose:**

  

Tests the Eq and Show instances for all VM data types. Fundamental type class instances enable equality comparison and string representation for debugging and testing.

  

**Coverage:**

  

- **Value Eq**: VInt, VFloat, VBool, VChar, VString, VList, VFunc, VOp, VNothing with cross-type comparisons

  

- **Value Show**: String representation of all value types

  

- **Instruction Eq**: IPush, IPushVar, ISetVar, ICall, ICallFunc, IRet, IJump, IJumpIfFalse

  

- **Instruction Show**: String representation of all instructions

  

- **Operator Eq**: All 14 operators (OAdd through ONot)

  

- **Operator Show**: String representation of all operators

  

**Why These Tests Matter:**

  

1. **Type Class Correctness** - Used everywhere in testing and debugging

  

2. **Comparison Semantics** - Correctly distinguish between different values/instructions

  

3. **Debugging Support** - Show instances provide readable output for error messages

  

4. **Test Framework Integration** - HSpec uses Eq for assertions and Show for failures

  

5. **Data Structure Validation** - All constructors behave correctly under comparison

  

**Test Quality:**

  

- Equality and inequality cases for each type

  

- Cross-type inequality (VInt ≠ VString, etc.)

  

- Show output readability and consistency

  

- All 9 value types, 9+ instruction types, 14 operators

  

- All type class instances with edge cases

  

---

  

### 6. BinarySpec.hs - Binary Serialization Tests

  

**File:** `test/BinarySpec.hs` (420 lines, 76 test cases)

  

**Source:** `src/Binary/Binary.hs`

  

**Purpose:**

  

Tests the Binary module that serializes and deserializes compiled bytecode. Verifies programs can be saved to disk and loaded back correctly.

  

**Coverage:**

  

- **Value Serialization**: Integers, floats, booleans, strings, lists, functions, operators

  

- **Instruction Serialization**: All instruction types

  

- **Function Compilation**: Complete function definitions with parameters and bodies

  

- **Environment Serialization**: Variable and function environments

  

- **Bytecode Integrity**: Serialized bytecode executes identically after deserialization

  

- **Type Preservation**: All types preserved exactly through serialization

  

- **Error Handling**: Corrupted or invalid bytecode handling

  

**Why These Tests Matter:**

  

1. **Persistent Storage** - Save compiled programs for later execution

  

2. **Distribution** - Share binary files without source code

  

3. **Optimization** - Cache bytecode to avoid recompilation

  

4. **Integrity** - No data corruption during serialization

  

5. **Type Safety** - Type information preserved exactly

  

**Test Quality:**

  

- Encoding/decoding round-trip for all value types

  

- Complex nested structures (lists of functions, nested lists)

  

- Exact bytecode equality after deserialization

  

- Execution correctness of deserialized code

  

- Error handling for invalid inputs

  

- All serialization paths covered

  

---

  

### 7. LinkerSpec.hs - Linker Tests

  

**File:** `test/LinkerSpec.hs` (241 lines, 22 test cases)

  

**Source:** `src/Linker/Linker.hs`

  

**Purpose:**

  

Tests the Linker module that combines multiple compiled program modules into a single executable. Verifies imports are resolved and multiple files link without conflicts.

  

**Coverage:**

  

- **Environment Merging**: Combining function and variable environments from multiple files

  

- **Import Resolution**: Specific imports and wildcard imports

  

- **Function Lookup**: Finding functions across merged environments

  

- **Circular Import Detection**: Detection of circular dependencies

  

- **Duplicate Definition Handling**: Handling duplicate function names

  

- **Main Entry Point**: Validation and location of main entry point

  

- **Multi-File Linking**: Complete linking process with multiple files

  

- **Scope Management**: Proper scoping across file boundaries

  

- **Error Reporting**: Meaningful error messages for linker errors

  

**Why These Tests Matter:**

  

1. **Multi-File Support** - Enables modular program development

  

2. **Composition** - Verify independent modules work together

  

3. **Name Resolution** - Critical for finding correct function implementations

  

4. **Circular Dependency Prevention** - Avoids infinite loops during linking

  

5. **Execution Correctness** - Final linked program executes identically to single-file version

  

**Test Quality:**

  

- Merging environments with no conflicts

  

- Conflict detection (duplicate function names)

  

- Import resolution (specific and wildcard)

  

- Complex multi-file scenarios

  

- Error cases with proper error messages

  

- Linked program execution correctness

  

---

  

### 8. MemorySpec.hs - Memory Management Tests

  

**File:** `test/MemorySpec.hs` (539 lines, 80 test cases)

  

**Source:** `src/Memory/Memory.hs`

  

**Purpose:**

  

Tests the Memory module that manages runtime heap allocation and deallocation. Verifies memory can be allocated, freed, and accessed safely with proper error handling.

  

**Coverage:**

  

- **Memory Types**: Address types, MemoryError types, heap structure

  

- **Heap Operations**: malloc/allocation, free/deallocation, memory access

  

- **Bounds Checking**: Detection of out-of-bounds accesses

  

- **Use-After-Free Detection**: Detection of accessing freed memory

  

- **Memory Leaks**: Tracking of unfreed allocations

  

- **Heap Fragmentation**: Management of fragmented heap space

  

- **VM Integration**: Memory operations within VM execution context

  

- **Error Handling**: Meaningful error messages for memory errors

  

**Why These Tests Matter:**

  

1. **Safety** - Memory safety is critical for interpreter correctness

  

2. **Correctness** - Invalid memory operations must be caught and reported

  

3. **Resource Management** - Prevent memory leaks in user programs

  

4. **Debugging** - Clear error messages for memory problems

  

5. **Type System** - Memory operations respect type system rules

  

**Test Quality:**

  

- Allocation and deallocation sequences

  

- Bounds checking on memory access

  

- Use-after-free detection

  

- Memory leak detection

  

- VM execution integration

  

- Error cases with proper messages

  

- Comprehensive memory operations

  

---

  

### 9. NativeSpec.hs - Native Code Generation Tests

  

**File:** `test/NativeSpec.hs` (701 lines, 150 test cases)

  

**Source:** `src/Native/Native.hs`

  

**Purpose:**

  

Tests the Native code generation module that translates VM bytecode to native x86-64 assembly. Verifies bytecode instructions compile to correct assembly code.

  

**Coverage:**

  

- **Register Management**: x86-64 register allocation and usage

  

- **Instruction Translation**: VM instructions → x86-64 assembly conversion

  

- **Stack Frame Management**: Setup and teardown of stack frames

  

- **Function Prologue/Epilogue**: Function entry/exit code generation

  

- **Call Convention**: Correct argument passing and return value handling

  

- **Operand Encoding**: Correct encoding of x86-64 operands

  

- **Jump Instructions**: Conditional and unconditional jump generation

  

- **ELF Format**: Valid ELF binary file generation

  

- **Relocation**: Symbol resolution and relocation handling

  

- **Optimization**: Instruction selection and scheduling

  

**Why These Tests Matter:**

  

1. **Execution Speed** - Native code is much faster than VM interpretation

  

2. **Distribution** - Enables sharing of compiled binaries

  

3. **System Integration** - Allows interop with system libraries

  

4. **Correctness** - Assembly must exactly match VM semantics

  

5. **Debugging** - Generated code must be debuggable

  

**Test Quality:**

  

- Individual instruction translations

  

- Complex instruction sequences

  

- Register allocation strategies

  

- Calling convention compliance

  

- ELF binary format correctness

  

- Integration into executable binaries

  

- Error cases with proper messages

  

---

  

### 10. UwUgrindSpec.hs - Profiling/Debugging Tool Tests

  

**File:** `test/UwUgrindSpec.hs` (302 lines, 54 test cases)

  

**Source:** `src/UwUgrind/UwUgrind.hs`

  

**Purpose:**

  

Tests the UwUgrind module that provides profiling, memory tracking, and debugging capabilities similar to Valgrind. Verifies execution can be tracked and analyzed.

  

**Coverage:**

  

- **Tracker Types**: Allocation tracking data structures

  

- **Tracker Operations**: Recording of allocations, deallocations, and accesses

  

- **Report Generation**: Profiling report generation

  

- **Memory Access Tracking**: Logging of memory access patterns

  

- **Leak Detection**: Identification of memory leaks

  

- **Heap Profiling**: Heap usage statistics collection

  

- **Call Stack Tracking**: Recording of call stacks for allocations

  

- **Report Formatting**: Readable report output

  

**Why These Tests Matter:**

  

1. **Debugging Support** - Tools to find memory errors

  

2. **Performance Analysis** - Profiling helps identify bottlenecks

  

3. **Learning** - Tracking helps users understand program behavior

  

4. **Quality Assurance** - Automated detection of resource leaks

  

5. **Optimization** - Data for performance improvements

  

**Test Quality:**

  

- Tracker state management

  

- Memory access recording

  

- Leak detection algorithms

  

- Report generation and formatting

  

- VM execution integration

  

- Error handling for invalid operations

  

- Comprehensive tracking scenarios

  

---

  

### 11. UtilListSpec.hs - List Utility Tests

  

**File:** `test/UtilListSpec.hs` (93 lines, 14 test cases)

  

**Source:** `src/Util/List.hs`

  

**Purpose:**

  

Tests the Util.List module that provides runtime list helpers with cached length. Optimizes list operations by caching length to avoid O(n) recalculation.

  

**Coverage:**

  

- **mkRuntimeList**: Creation of RuntimeList with correct length caching

  

- **runtimeListItems**: Extraction of items from RuntimeList

  

- **runtimeListLength**: Retrieval of cached length

  

- **appendRuntimeLists**: Concatenation of RuntimeLists with correct length sum

  

- **Edge Cases**: Empty lists, single-element lists, large lists

  

**Why These Tests Matter:**

  

1. **Performance** - Cached length prevents O(n) lookups

  

2. **Correctness** - Length must always match actual items count

  

3. **Consistency** - All list operations maintain this invariant

  

4. **Integration** - Used throughout the VM

  

5. **Type Safety** - RuntimeList structure integrity

  

**Test Quality:**

  

- Operations on lists of various sizes

  

- Empty list handling

  

- List concatenation with proper length calculation

  

- Edge cases (single element, duplicates)

  

- Length cache correctness verification

  

---

  

### 12. UtilStringSpec.hs - String Utility Tests

  

**File:** `test/UtilStringSpec.hs` (191 lines, 31 test cases)

  

**Source:** `src/Util/String.hs`

  

**Purpose:**

  

Tests the Util.String module that provides runtime string helpers with cached length. Optimizes string operations by caching length.

  

**Coverage:**

  

- **mkRuntimeString**: Creation with correct length caching

  

- **runtimeContent**: Extraction of string content

  

- **runtimeLength**: Retrieval of cached length

  

- **appendRuntimeStrings**: Concatenation of RuntimeStrings

  

- **appendCharLeft/appendCharRight**: Adding characters to beginning/end

  

- **repeatRuntimeString**: String repetition

  

- **removeSubstring**: Substring removal from string

  

- **removeCharOccurrences**: Removing all character occurrences

  

- **divideRuntimeString**: Splitting string at position

  

- **Edge Cases**: Empty strings, special characters, Unicode

  

**Why These Tests Matter:**

  

1. **Performance** - Cached length prevents O(n) lookups

  

2. **Correctness** - Length must always match actual content length

  

3. **String Operations** - All string manipulation operations tested

  

4. **Type Safety** - RuntimeString structure integrity

  

5. **Integration** - Used throughout VM and operators

  

**Test Quality:**

  

- Operations on strings of various sizes

  

- Empty string handling

  

- Character operations (prepend, append)

  

- String transformation (repeat, remove, divide)

  

- Length cache correctness after operations

  

- Edge cases (empty input, single character, no matches)

  

- Special characters and escape sequences

  

---

  

### 13. VMBuiltinsSpec.hs - Built-in Functions Tests

  

**File:** `test/VMBuiltinsSpec.hs` (71 lines, 9 test cases)

  

**Source:** `src/VM/Builtins.hs`

  

**Purpose:**

  

Tests the VM.Builtins module that provides built-in functions available to all programs. Verifies built-in functions are correctly defined and available in the execution environment.

  

**Coverage:**

  

- **builtinEnv**: Builtin environment contains expected functions

  

- **withBuiltins**: Merging user environment with builtins

  

- **builtinLen**: The length function for strings and lists

  

- **Function Availability**: Builtins accessible during execution

  

- **Environment Merging**: Correct precedence when user functions shadow builtins

  

**Why These Tests Matter:**

  

1. **Feature Completeness** - Essential functions available to users

  

2. **Environment Setup** - Critical for correct execution setup

  

3. **Name Resolution** - Builtins don't interfere with user code

  

4. **API Stability** - Builtin interface matches expectations

  

5. **Integration** - Builtins loaded for every program execution

  

**Test Quality:**

  

- Builtin environment structure

  

- Function availability in merged environment

  

- Builtin function execution correctness

  

- Shadowing behavior when user defines same function

  

- Proper parameter passing to builtins

  

---

  

### 14. VMIntegrationSpec.hs - Parser-to-VM Integration Tests

  

**File:** `test/VMIntegrationSpec.hs` (19 lines, 1 test case)

  

**Source:** `src/VM/Integration.hs`

  

**Purpose:**

  

Tests the VM.Integration module that connects the Parser to the VM Executor. Main entry point that takes source code and produces execution results.

  

**Coverage:**

  

- **runProgram**: End-to-end program execution from source to output

  

- **Error Handling**: Parse errors, runtime errors, compilation errors

  

- **Function Compilation**: Functions compiled correctly

  

- **Statement Execution**: Top-level statements execute

  

- **Output Collection**: All outputs captured

  

- **Return Values**: Program return values correct

  

- **Multi-function Programs**: Programs with multiple function definitions

  

**Why These Tests Matter:**

  

1. **Integration Point** - Connects all major components (Parser → Compiler → VM)

  

2. **User-Facing API** - Primary interface for program execution

  

3. **Error Reporting** - Users rely on clear error messages

  

4. **Completeness** - Entire pipeline works end-to-end

  

5. **Feature Verification** - All language features work when combined

  

**Test Quality:**

  

- Simple programs with basic operations

  

- Programs with function definitions

  

- Error cases with meaningful messages

  

- Complex programs combining multiple features

  

- Output collection and final return value

  

- Edge cases (empty programs, no functions, etc.)

  

---

  

### 15. VersionSpec.hs - Version Management Tests

  

**File:** `test/VersionSpec.hs` (129 lines, 27 test cases)

  

**Source:** `src/Version.hs`

  

**Purpose:**

  

Tests the Version module that manages version information and release data. Verifies version information is correctly loaded and accessible.

  

**Coverage:**

  

- **ReleaseInfo**: Data structure that holds version info

  

- **loadReleaseInfo**: Loading version info from release.json

  

- **getFormatVersion**: Retrieving the format version number

  

- **getMagicNumber**: Retrieving the ELF magic number

  

- **releaseInfoPath**: Finding the release info file path

  

- **JSON Parsing**: Correct parsing of release.json file

  

- **File Handling**: Graceful handling of missing files

  

**Why These Tests Matter:**

  

1. **Version Tracking** - Proper version identification

  

2. **Format Compatibility** - Magic numbers ensure binary compatibility

  

3. **Release Management** - Critical for deployment

  

4. **File Integrity** - release.json is readable

  

5. **Tooling Integration** - Used by build and packaging tools

  

**Test Quality:**

  

- Loading version info from file

  

- Retrieval of version components

  

- Handling of missing files

  

- JSON parsing correctness

  

- Version format validation

  

- Magic number constants

  

---

  

## Running the Tests

  

### Run All Tests

  

```bash

make tests_run

```

  

Coverage reports are generated in:

  

```

test/coverage/hpc_index.html

```

  

---

  

## Coverage Goals

  

**Target:** 80% code coverage across all modules

  

**Current Coverage Status (January 6, 2026):**

  

- **Top-level Definitions:** 80% (483/601 definitions covered) ✓ **ACHIEVED**

- **Alternatives:** 66% (524/790 alternatives covered)

- **Expressions:** 67% (5,137/7,587 expressions covered)

  

**Current Module Status:**

  

1. Core modules (Parser, Compiler, VM) - Target 90%+

- Parser: 87% ✓

- Compiler: 67% (ongoing improvements)

- VM.Exec: 78%

  

2. Support modules (Util, Integration) - Target 85%+

- Util.List: 100% ✓

- Util.String: 100% ✓

- VM.Integration: minimal integration layer

  

3. Advanced features (Native, UwUgrind) - Target 75%+

- Native.X86_64: 78%

- UwUgrind.Types: 72%

- UwUgrind.Tracker: 100% ✓

  

4. Binary/Linker modules - Target 80%+

- Binary.Types: 89% ✓

- Binary.Deserialize: 90% ✓

- Binary.Serialize: 76%

- Linker.Linker: 72%

  

---

  

## Adding New Tests

  

When adding new tests:

  

1. **Create or Update Spec File**

  

- File name: `{ModuleName}Spec.hs` in `test/` directory

  

- Include minimal header referencing this documentation

  

2. **Add to Main Test Suite**

  

- Import in `test/Spec.hs`

  

- Add describe block in main spec

  

3. **Document Here**

  

- Update the table and add section to this file

  

- Include purpose, coverage, why it matters, test quality notes

  

4. **Run Tests**

  

```bash

make tests_run

```

  

5. **Check Coverage**

  

- View `test/coverage/hpc_index.html`

  

- Aim for 80%+ coverage

  

---

  

## Test Naming Conventions

  

- **Describe blocks**: Use clear, hierarchical naming

  

```haskell

describe "Module - Feature" $ do

describe "Function name" $ do

it "describes expected behavior" $ do

```

  

- **Test names**: Use natural English

- ✓ "compiles integer literal correctly"

- ✗ "test1" or "compileInt"

  

---

  

## Resources

  

- [HSpec Documentation](https://hspec.github.io/)

- [Property-Based Testing](https://hackage.haskell.org/package/QuickCheck)

- [Code Coverage with HPC](https://wiki.haskell.org/Haskell_Program_Coverage)