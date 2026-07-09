# Binary Format (.gbc / .owo)

  

## File Extensions

  

GLaDOS uses two binary formats:

  

- **`.owo`** - Object file (single compiled module)

- **`.gbc`** - GLaDOS Bytecode (linked executable)

  

The difference? An `.owo` is like a `.o` file in C - it's one compiled source file. A `.gbc` is like an executable - it's multiple `.owo` files linked together with an entry point.

  

## Why a Custom Format?

  

We considered using existing formats:

- **LLVM Bitcode** - Too heavy, adds LLVM dependency

- **WebAssembly** - Different execution model

- **JVM Class files** - Java-specific assumptions

  

Our needs were simple:

1. Store functions and their bytecode

2. Store constant values

3. Support linking multiple files

4. Be easy to debug (readable with a hex editor)

  

So we made our own. It's not fancy, but it works.

  

## The GBC1 Format

  

```

┌─────────────────────────────────────┐

│ Header │

├─────────────────────────────────────┤

│ Magic Number "GBC1" 4 bytes │

│ Version uint32 4 bytes │

│ Flags uint32 4 bytes │

│ Entry Point string variable │

├─────────────────────────────────────┤

│ Function Table │

├─────────────────────────────────────┤

│ Function Count uint32 4 bytes │

│ Functions... variable │

├─────────────────────────────────────┤

│ Instruction Stream │

├─────────────────────────────────────┤

│ Instructions... variable │

└─────────────────────────────────────┘

```

  

### Magic Number

  

Every `.gbc` file starts with `GBC1` (0x47 0x42 0x43 0x31). This lets us quickly validate that a file is actually a GLaDOS binary and not random garbage.

  

### Strings

  

Strings are length-prefixed:

```

[length: 4 bytes][content: length bytes]

```

  

Example: "main" → `04 00 00 00 6D 61 69 6E`

  

### Values

  

Values are tagged with a type byte:

  

| Tag | Type | Format |

|-----|------|--------|

| 0x00 | Int | 4 bytes signed |

| 0x01 | Float | 8 bytes IEEE754 |

| 0x02 | Bool | 1 byte (0/1) |

| 0x03 | String | length-prefixed |

| 0x04 | List | count + elements |

| 0x05 | Operator | 1 byte op code |

| 0x06 | Pointer | 4 bytes address |

  

### Instructions

  

Each instruction is an opcode byte followed by its arguments:

  

```

┌──────────┬─────────────────────┐

│ Opcode │ Arguments │

│ 1 byte │ variable │

└──────────┴─────────────────────┘

```

  

#### Opcode Table

  

| Opcode | Instruction | Arguments |

|--------|-------------|-----------|

| 0x01 | IPush | value |

| 0x02 | IPop | - |

| 0x03 | ICall | - |

| 0x04 | IJump | offset (4 bytes) |

| 0x05 | IJumpIfFalse | offset (4 bytes) |

| 0x06 | IGetVar | name (string) |

| 0x07 | ISetVar | name (string) |

| 0x08 | ICallFunc | name, argcount |

| 0x09 | IRet | - |

| 0x0A | IPrint | - |

| 0x0B | IShow | - |

| 0x0C | IOp | operator |

| 0x0D | IDefineFunc | name, params |

| 0x0E | IEndFunc | - |

| 0x0F | IMalloc | - |

| 0x10 | IFree | - |

| 0x11 | IMemRead | - |

| 0x12 | IMemWrite | - |

| 0x13 | IMemSize | - |

  

## Serialization Code

  

The serialization lives in `src/Binary/`:

  

```

Binary/

├── Types.hs -- Opcode constants, tag values

├── Serialize.hs -- Encoding (Haskell → bytes)

└── Deserialize.hs -- Decoding (bytes → Haskell)

```

  

### Encoding Example

  

```haskell

serializeInstr :: Instruction -> ByteString

serializeInstr (IPush val) =

BS.singleton opPush <> serializeValue val

serializeInstr IMalloc =

BS.singleton opMalloc

```

  

### Decoding Example

  

```haskell

deserializeInstr :: ByteString -> Maybe (Instruction, ByteString)

deserializeInstr bs = case BS.uncons bs of

Just (op, rest)

| op == opPush -> deserializePush rest

| op == opMalloc -> Just (IMalloc, rest)

_ -> Nothing

```

  

## Disassembly

  

You can inspect any `.gbc` or `.owo` file:

  

```bash

glados disasm myprogram.gbc

```

  

Output looks like:

```

Function: main (0 params)

0000: IPush (VInt 10)

0001: IMalloc

0002: ISetVar "buf"

0003: IGetVar "buf"

0004: IFree

0005: IPush (VInt 0)

0006: IRet

```

  

This is invaluable for debugging compiler issues.

  

## Versioning

  

The version field lets us evolve the format without breaking old files. Current version is 1. If we add new instructions, we bump the version and the loader can handle both.

  

## Endianness

  

Everything is little-endian (x86 native). We don't support big-endian machines. If someone wants to run GLaDOS on a mainframe, they can submit a PR.