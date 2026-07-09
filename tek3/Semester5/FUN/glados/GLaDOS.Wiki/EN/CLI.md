# GLaDOS Command Line Interface

This document describes all available commands and options for the GLaDOS compiler and runtime.

---

## Basic Usage

```bash
./glados [options] <file> [arguments...]
```

---

## File Execution

### Run UwU Source File

```bash
./glados program.uwu
```

Interprets and executes a `.uwu` source file directly.

### Run with Arguments

```bash
./glados program.uwu "arg1" "arg2" "arg3"
```

Arguments are available in the program via `argc` and `argv`:
- `argc` - Number of arguments (int)
- `argv` - List of argument strings (list string)

### Run Bytecode File

```bash
./glados program.gbc
```

Executes a pre-compiled bytecode file.

---

## Compilation Options

### Compile to Bytecode

```bash
./glados -c program.uwu
./glados -c program.uwu -o output.gbc
```

Compiles source to GLaDOS bytecode format (`.gbc`).

| Option | Description |
|--------|-------------|
| `-c` | Enable compilation mode |
| `-o <file>` | Specify output file (default: input name with `.gbc` extension) |

### Compile to Assembly

```bash
./glados -S program.uwu
./glados -S program.uwu -o output.asm
```

Generates x86_64 assembly code.

### Compile to Native Binary

```bash
./glados --native program.uwu
./glados --native program.uwu -o executable
```

Compiles directly to a native Linux executable (ELF64).

---

## Inspection Commands

### Disassemble Bytecode

```bash
./glados -d program.gbc
./glados --disassemble program.gbc
```

Shows human-readable disassembly of bytecode.

### Dump AST

```bash
./glados --dump-ast program.uwu
```

Prints the Abstract Syntax Tree of the parsed program.

---

## Memory Debugging (UwUgrind)

GLaDOS includes a memory debugger called UwUgrind for detecting memory leaks.

### Run with Memory Tracking

```bash
./glados --uwugrind program.uwu
```

Executes the program with memory allocation tracking and reports leaks.

### Example Output

```
==== UwUgrind Memory Report ====

Memory Summary:
  Total allocations: 5
  Total frees: 4
  Memory leaks: 1

Leaked Blocks:
  Block at address 0x1000, size 100 cells

==================================
```

---

## REPL Mode

### Start Interactive REPL

```bash
./glados -i
./glados --interactive
```

Starts an interactive Read-Eval-Print Loop.

```
GLaDOS REPL - Type expressions or :help for commands
> 2 + 2
4
> fun double int x -> int ~ push x * 2 nofun
<function defined>
> double(21)
42
> :quit
```

### REPL Commands

| Command | Description |
|---------|-------------|
| `:help` | Show help |
| `:quit` / `:q` | Exit REPL |
| `:clear` | Clear environment |
| `:load <file>` | Load and execute file |

---

## Information Commands

### Version

```bash
./glados --version
./glados -v
```

### Help

```bash
./glados --help
./glados -h
```

---

## Exit Codes

| Code | Description |
|------|-------------|
| 0 | Success |
| 84 | Error (compilation, runtime, or usage error) |

---

## Examples

### Complete Workflow

```bash
# 1. Write your program
cat > hello.uwu << 'EOF'
fun main nothing -> int
~ show "Hello, World!\n"
~ push 0
nofun
~ main()
EOF

# 2. Run directly (interpreted)
./glados hello.uwu

# 3. Compile to bytecode
./glados -c hello.uwu -o hello.gbc

# 4. Run bytecode
./glados hello.gbc

# 5. Compile to native
./glados --native hello.uwu -o hello
./hello
```

### Running with Arguments

```bash
# Program that uses arguments
cat > greet.uwu << 'EOF'
fun main nothing -> int
~ if argc < 1
~   show "Usage: greet <name>\n"
~   push 84
~ else
~   show "Hello, "
~   show argv[0]
~   show "!\n"
~   push 0
~ noif
nofun
~ main()
EOF

./glados greet.uwu "Alice"
# Output: Hello, Alice!
```

### Memory Debugging

```bash
# Program with potential memory leak
cat > leak.uwu << 'EOF'
~ pointew p1 = mawwoc(100)
~ pointew p2 = mawwoc(50)
~ fwee(p1)
>.< Oops, forgot to free p2!
EOF

./glados --uwugrind leak.uwu
# Reports the memory leak
```