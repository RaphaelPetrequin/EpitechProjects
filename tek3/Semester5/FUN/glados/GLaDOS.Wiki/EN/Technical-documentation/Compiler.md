# Compiler

  

## The Big Picture

  

The compiler's job is straightforward: take an AST (what the parser produces) and turn it into bytecode (what the VM executes). Sounds simple, but the devil is in the details.

  

## Two Modes, One Goal

  

We have two compilation targets:

  

### VM Mode (default)

Produces stack-based bytecode for the GLaDOS VM. This is what you get with `glados build`.

  

### Native Mode

Produces x86_64 assembly that gets assembled into an ELF binary. Use `glados native` for this.

  

Both modes share the same front-end (parsing, AST) but diverge at code generation.

  

## How Expressions Compile

  

Let's walk through some examples to see how source code becomes instructions.

  

### Simple Values

  

```uwu

~ 42

```

  

Becomes:

```

IPush (VInt 42)

```

  

Easy. Just push the value.

  

### Binary Operations

  

```uwu

~ 1 + 2

```

  

Becomes:

```

IPush (VInt 2) -- Push right operand first

IPush (VInt 1) -- Then left

IPush (VOp OAdd) -- Then the operator

ICall -- Apply it

```

  

Why right-to-left? Because when `ICall` pops the stack, it gets `op`, then `left`, then `right` - which is the order we need for `left op right`.

  

### Variables

  

```uwu

~ int x = 10

~ x + 5

```

  

Becomes:

```

IPush (VInt 10)

ISetVar "x"

IGetVar "x"

IPush (VInt 5)

IPush (VOp OAdd)

ICall

```

  

### Function Calls

  

```uwu

~ foo(1, 2)

```

  

Becomes:

```

IPush (VInt 2) -- Args right to left

IPush (VInt 1)

ICallFunc "foo" 2 -- Call with arg count

```

  

## How Statements Compile

  

### Conditionals

  

```uwu

~ if x > 0

~ show 1

~ noif

```

  

Becomes:

```

IGetVar "x"

IPush (VInt 0)

IPush (VOp OGreater)

ICall

IJumpIfFalse +3 -- Skip the body if false

IPush (VInt 1)

IShow

-- (continue here)

```

  

The tricky part is calculating jump offsets. We do a first pass to count instructions, then fill in the offsets.

  

### Loops

  

```uwu

~ loop if x > 0

~ x -= 1

~ noloop

```

  

Becomes:

```

label_start:

IGetVar "x"

IPush (VInt 0)

IPush (VOp OGreater)

ICall

IJumpIfFalse label_end

IGetVar "x"

IPush (VInt 1)

IPush (VOp OSub)

ICall

ISetVar "x"

IJump label_start

label_end:

```

  

## Memory Operations

  

These were added recently and follow the same pattern.

  

### Allocation

  

```uwu

~ pointew buf = mawwoc(10)

```

  

Becomes:

```

IPush (VInt 10) -- Size

IMalloc -- Returns pointer

ISetVar "buf"

```

  

### Read/Write

  

```uwu

~ memwwite(buf, 0, 42)

~ int val = memwead(buf, 0)

```

  

Becomes:

```

IGetVar "buf"

IPush (VInt 0)

IPush (VInt 42)

IMemWrite

  

IGetVar "buf"

IPush (VInt 0)

IMemRead

ISetVar "val"

```

  

### Free

  

```uwu

~ fwee(buf)

```

  

Becomes:

```

IGetVar "buf"

IFree

```

  

## The Compiler Structure

  

```

src/Compiler/

├── Compiler.hs -- Main entry point, orchestration

├── Expr.hs -- Expression compilation

├── Stmt.hs -- Statement compilation

└── Types.hs -- Type utilities, operator conversion

```

  

### Why Split It Up?

  

Originally everything was in one file. It grew to 800+ lines and became hard to navigate. Splitting by concern made it manageable:

  

- **Expr.hs** - "How do I compile this expression?"

- **Stmt.hs** - "How do I compile this statement?"

- **Compiler.hs** - "How do I compile a whole program?"

  

Each module has a clear responsibility.

  

## Error Handling

  

The compiler can fail for several reasons:

- Undefined variables

- Type mismatches

- Invalid operations

  

We use `Either CompileError [Instruction]` throughout:

```haskell

compile :: Expr -> Either CompileError [Instruction]

```

  

Errors propagate up with context, so you get messages like:

```

Compile error: undefined variable 'foo' in expression at line 42

```

  

## Optimization (Or Lack Thereof)

  

We don't do much optimization. Here's why:

  

1. **Simplicity** - Every optimization is a potential bug source

2. **Transparency** - What you write is what runs

3. **Debuggability** - Optimized code is harder to trace

  

The one optimization we do: constant folding for obvious cases like `1 + 2` → `3`.

  

If you need speed, the native backend is the answer, not optimizer passes.

  

## Adding New Features

  

When we added memory operations, here's what we touched:

  

1. **AST.hs** - New expression/statement types

2. **Parser.hs** - New syntax

3. **Compiler/Expr.hs** - New expression cases

4. **Compiler/Stmt.hs** - New statement cases

5. **VM/Type.hs** - New instructions

6. **VM/Exec.hs** - New instruction handlers

  

The pattern is always the same: AST → Parser → Compiler → VM. Follow the data flow.