# Virtual Machine (VM)

  

## Overview

  

The GLaDOS VM is a stack-based virtual machine that executes compiled bytecode. If you've ever used the JVM or Python's bytecode interpreter, the concept is similar - but simpler.

  

**Important distinction**: The VM is stack-based for *execution*, but also has a *heap* for dynamic memory allocation. These are two separate concepts:

- **Stack** = How instructions pass data around (push/pop model)

- **Heap** = Where dynamically allocated memory lives (`mawwoc`/`fwee`)

  

Think of it like C: function calls use the stack, but `malloc` gives you heap memory. Same idea here.

  

## Why Stack-Based?

  

We had two options: stack-based or register-based.

  

**Stack-based** (what we chose):

- Push values onto a stack

- Operations pop operands and push results

- No need to track which register holds what

  

**Register-based** (like Lua 5.0+):

- Values live in virtual registers

- Instructions specify source/destination registers

- Faster execution, more complex compilation

  

We went with stack-based because:

1. The compiler is much simpler - you just push, operate, push, operate

2. Bytecode is more compact - no register operands in every instruction

3. Debugging is easier - just print the stack

  

The performance hit is real but acceptable. For a language focused on learning and fun, simplicity wins.

  

## Instruction Set

  

### Stack Operations

  

| Instruction | Description |

|-------------|-------------|

| `IPush val` | Push a value onto the stack |

| `IPop` | Remove top value from stack |

| `IDup` | Duplicate top value |

| `ISwap` | Swap top two values |

  

### Arithmetic & Logic

  

| Instruction | Description |

|-------------|-------------|

| `ICall` | Call operator (pops op + 2 args, pushes result) |

| `IOp op` | Apply binary operator |

  

The `ICall` instruction is interesting - it expects the stack to have: `[arg2, arg1, operator]` and it applies the operator. This lets us treat operators as first-class values.

  

### Variables

  

| Instruction | Description |

|-------------|-------------|

| `IGetVar name` | Push variable value onto stack |

| `ISetVar name` | Pop stack and store in variable |

  

### Control Flow

  

| Instruction | Description |

|-------------|-------------|

| `IJump offset` | Unconditional jump |

| `IJumpIfFalse offset` | Jump if top of stack is falsy |

| `IReturn` | Return from function |

| `IRet` | Return with value on stack |

  

### Functions

  

| Instruction | Description |

|-------------|-------------|

| `ICallFunc name nargs` | Call function with n arguments |

| `IDefineFunc name` | Start function definition |

| `IEndFunc` | End function definition |

  

### I/O

  

| Instruction | Description |

|-------------|-------------|

| `IPrint` | Print top of stack |

| `IShow` | Print without newline |

  

### Memory Operations

  

| Instruction | Description |

|-------------|-------------|

| `IMalloc` | Allocate memory (size on stack) |

| `IFree` | Free memory (pointer on stack) |

| `IMemRead` | Read from memory (ptr, offset on stack) |

| `IMemWrite` | Write to memory (ptr, offset, value on stack) |

| `IMemSize` | Get block size (pointer on stack) |

  

## Execution Model

  

### The State

  

```haskell

data ExecState = ExecState

{ esEnv :: Environment -- Variables

, esHeap :: Heap -- Memory blocks

, esOutputs :: [String] -- Printed output

}

```

  

The VM maintains:

- An **environment** mapping names to values

- A **heap** for dynamic memory

- An **output buffer** for print statements

  

### How Execution Works

  

```

1. Fetch instruction at current position

2. Execute instruction (may modify stack, env, heap)

3. Advance position (or jump)

4. Repeat until done

```

  

For a simple example, let's trace `1 + 2`:

  

```

Instructions: [IPush 2, IPush 1, IPush (VOp OAdd), ICall]

  

Step 1: IPush 2

Stack: [2]

  

Step 2: IPush 1

Stack: [2, 1]

  

Step 3: IPush (VOp OAdd)

Stack: [2, 1, +]

  

Step 4: ICall

Pop operator (+), pop args (1, 2)

Compute 1 + 2 = 3

Stack: [3]

```

  

### Error Handling

  

The VM can fail in several ways:

- Stack underflow (popping empty stack)

- Undefined variable

- Type mismatch

- Memory errors (null ptr, bounds, etc.)

  

All errors include context about what went wrong. No silent failures.

  

## Memory in the VM

  

The VM's heap is a map from addresses to memory blocks:

  

```haskell

data Heap = Heap

{ heapBlocks :: Map Address MemoryBlock

, heapFreed :: Set Address -- For use-after-free detection

, heapNextAddr :: Address

}

```

  

When you call `mawwoc(10)`:

1. VM pops the size (10)

2. Allocates a new block with 10 slots

3. Pushes the pointer address

  

When you call `fwee(ptr)`:

1. VM pops the pointer

2. Moves block from active to freed set

3. Future access attempts will fail

  

This design catches common memory bugs that would silently corrupt data in C.

  

## Performance Considerations

  

The VM isn't trying to be fast - it's trying to be correct and debuggable. That said, we made some choices:

  

- **Lazy evaluation** where possible

- **Direct function lookup** (Map, not linear search)

- **Tail call optimization** for recursive functions

  

If you need speed, use `glados native` to compile to x86_64.

  

## Debugging Tips

  

When something goes wrong:

  

1. Use `glados disasm file.gbc` to see the bytecode

2. Check the instruction sequence makes sense

3. Look for stack imbalances (more pops than pushes)

  

The most common bug is forgetting that `ICall` pops 3 values but only pushes 1.