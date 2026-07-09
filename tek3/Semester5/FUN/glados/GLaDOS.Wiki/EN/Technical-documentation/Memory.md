# Memory Management

  

## Why Manual Memory?

  

Most modern languages have garbage collection. So why did we go with manual memory management?

  

1. **Educational value** - Understanding memory helps you understand computers

2. **Predictability** - No GC pauses, no hidden allocations

3. **Control** - You decide when memory is freed

4. **Simplicity** - Implementing a GC is complex; malloc/free is straightforward

  

That said, manual memory is error-prone. So we added safety checks that catch common bugs at runtime instead of silently corrupting memory.

  

## The UwU Syntax

  

We kept the cute theme:

  

| Operation | C Equivalent | UwU Syntax |

|-----------|--------------|------------|

| Allocate | `malloc(n)` | `mawwoc(n)` |

| Free | `free(ptr)` | `fwee(ptr)` |

| Read | `ptr[i]` | `memwead(ptr, i)` |

| Write | `ptr[i] = v` | `memwwite(ptr, i, v)` |

| Size | (no equiv) | `memsizew(ptr)` |

  

The type for pointers is `pointew`.

  

## How It Works

  

### Allocation

  

```uwu

pointew buf = mawwoc(10)

```

  

This allocates a block of 10 cells. Each cell can hold one value (int, pointer, etc.). The returned pointer is just an integer address internally.

  

### Writing

  

```uwu

memwwite(buf, 0, 42) ~~ buf[0] = 42

memwwite(buf, 5, 100) ~~ buf[5] = 100

```

  

The offset is zero-based. Writing outside the block's bounds is an error.

  

### Reading

  

```uwu

int x = memwead(buf, 0) ~~ x = buf[0]

```

  

Returns the value at that offset. Reading uninitialized cells returns 0 (we zero-initialize).

  

### Getting Size

  

```uwu

int size = memsizew(buf) ~~ size = 10

```

  

Useful when you pass a pointer to a function and need to know how big it is.

  

### Freeing

  

```uwu

fwee(buf)

```

  

Marks the memory as freed. The pointer becomes invalid.

  

## Safety Features

  

### Null Pointer Detection

  

```uwu

pointew p = 0 ~~ null pointer

memwead(p, 0) ~~ Runtime error: null pointer access

```

  

Address 0 is reserved as null. Any operation on it fails.

  

### Bounds Checking

  

```uwu

pointew buf = mawwoc(5)

memwwite(buf, 10, 42) ~~ Runtime error: out of bounds access at 1[10]

```

  

Every read/write checks that the offset is within `[0, size)`.

  

### Double Free Detection

  

```uwu

pointew buf = mawwoc(10)

fwee(buf)

fwee(buf) ~~ Runtime error: double free: 1

```

  

We track which addresses have been freed. Freeing twice is an error.

  

### Use After Free Detection

  

```uwu

pointew buf = mawwoc(10)

fwee(buf)

memwead(buf, 0) ~~ Runtime error: use after free: 1

```

  

After freeing, the address is marked as "freed but not reallocated". Any access to it fails.

  

### Invalid Size Detection

  

```uwu

pointew buf = mawwoc(0) ~~ Runtime error: allocation failed for size 0

pointew buf = mawwoc(-5) ~~ Runtime error: allocation failed for size -5

```

  

You can't allocate zero or negative bytes.

  

## Implementation Details

  

### The Heap Structure

  

```haskell

data Heap = Heap

{ heapBlocks :: Map Address MemoryBlock

, heapFreed :: Set Address

, heapNextAddr :: Address

}

  

data MemoryBlock = MemoryBlock

{ blockSize :: Size

, blockData :: Map Offset Value

}

```

  

The heap is a map from addresses to blocks. Each block knows its size and stores values by offset.

  

### Why Track Freed Addresses?

  

```haskell

heapFreed :: Set Address

```

  

This is the key to use-after-free detection. When you free a block, we:

1. Remove it from `heapBlocks`

2. Add its address to `heapFreed`

  

On any memory operation, we check:

1. Is the address in `heapBlocks`? → Valid

2. Is the address in `heapFreed`? → Use after free!

3. Neither? → Invalid pointer

  

This uses more memory but catches bugs that would be silent in C.

  

### The Pointer Type

  

```haskell

newtype Pointer = Pointer { ptrAddress :: Address }

type Address = Int

```

  

A pointer is just a wrapped integer. Address 0 is null. Addresses are assigned sequentially starting from 1.

  

### Memory Errors

  

```haskell

data MemoryError

= NullPointerAccess

| InvalidPointer Address

| DoubleFree Address

| OutOfBounds Address Offset

| UseAfterFree Address

```

  

Each error carries context so you know what went wrong.

  

## VM Integration

  

The VM's execution state includes the heap:

  

```haskell

data ExecState = ExecState

{ esEnv :: Environment

, esHeap :: Heap -- ← Memory lives here

, esOutputs :: [String]

}

```

  

Memory instructions modify `esHeap`:

  

```haskell

execInstr IMalloc state stack = do

let (VInt size : rest) = stack

(ptr, newHeap) <- malloc size (esHeap state)

return (state { esHeap = newHeap }, VPointer ptr : rest)

```

  

## Example: Dynamic Array

  

Here's a more complete example:

  

```uwu

fun make_array int size -> pointew

~ pointew arr = mawwoc(size)

~ int i = 0

~ loop if i < size

~ memwwite(arr, i, i * i)

~ i += 1

~ noloop

~ arr

nofun

  

fun sum_array pointew arr, int size -> int

~ int total = 0

~ int i = 0

~ loop if i < size

~ total += memwead(arr, i)

~ i += 1

~ noloop

~ total

nofun

  

fun main nothing -> int

~ pointew squares = make_array(5)

~ int result = sum_array(squares, 5)

~ show result

~ fwee(squares)

~ 0

nofun

```

  

This creates an array of squares [0, 1, 4, 9, 16], sums them (30), and cleans up.

  

## Future Improvements

  

Things we might add:

  

- **Garbage collection** - Automatic memory management as an option

- **Reference counting** - Simpler than full GC

- **Memory pools** - Faster allocation for same-size objects

- **Debugging mode** - Track allocation sites for leak detection

  

For now, manual memory with safety checks is a good balance between control and safety.