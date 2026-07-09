# Formal Grammar of the GLaDOS Language (.uwu)

This document describes the formal grammar of the GLaDOS language in BNF (Backus-Naur Form).

---

## Table of Contents

1. [Main Grammar](#main-grammar)
2. [Expressions](#expressions)
3. [Types](#types)
4. [Memory Operations](#memory-operations)
5. [Identifiers and Lexical Elements](#identifiers-and-lexical-elements)
6. [Built-in Functions](#built-in-functions)
7. [Special Variables](#special-variables)
8. [Operator Precedence](#operator-precedence)
9. [Examples](#examples)

---

## Main Grammar

```bnf
Program ::= SpacesOrComments Import* Function* Statement* SpacesOrComments EOF

Import ::= "bring" Space ImportFunctions SpaceOrComments "from" Space FilePath

ImportFunctions ::= "*" | Identifier ("," Identifier)*

FilePath ::= (AlphaNum | "." | "/" | "_" | "-")+

Function ::= "fun" Space Identifier Space Parameters SpaceOrComments "->" Space Type SpaceOrComments Statement* "nofun"

Parameters ::= "nothing" | Parameter ("," Parameter)*

Parameter ::= Type Space Identifier

Statement ::= "~" SpaceOrComments ( LoopWhile | LoopForEach | LoopFor | If | Push | Assign | Show | Stop | Skip | Expression )

LoopWhile ::= "loop" SpaceOrComments "if" SpaceOrComments Expression SpaceOrComments Statement* "~"? SpaceOrComments "noloop"

LoopFor ::= "loop" SpaceOrComments Identifier SpaceOrComments "from" SpaceOrComments Expression SpaceOrComments "to" SpaceOrComments Expression SpaceOrComments Statement* "~"? SpaceOrComments "noloop"

LoopForEach ::= "loop" SpaceOrComments "each" SpaceOrComments Identifier SpaceOrComments "in" SpaceOrComments Expression SpaceOrComments Statement* "~"? SpaceOrComments "noloop"

If ::= "if" Space Expression SpaceOrComments Statement* (ElseIfBlock)* (ElseBlock)? SpaceOrComments "~"? SpaceOrComments "noif"

ElseIfBlock ::= ("elif" | "else" Space "if") Space Expression SpaceOrComments Statement*

ElseBlock ::= "else" SpaceOrComments Statement*

Push ::= "push" Space Expression

Assign ::= CompoundAssign | VariableAssign | Reassign

CompoundAssign ::= Identifier Space CompoundOp Space Expression

VariableAssign ::= Type Space Identifier Space "=" Space Expression

Reassign ::= Identifier SpaceOrComments "=" SpaceOrComments Expression

CompoundOp ::= "+=" | "-=" | "*=" | "/=" | "%="

Show ::= "show" Space Expression

Stop ::= "stop"

Skip ::= "skip"
```

---

## Expressions

Expressions follow a precedence hierarchy (from lowest to highest):

```bnf
Expression ::= LogicalOr

LogicalOr ::= LogicalAnd ("||" LogicalAnd)*

LogicalAnd ::= Comparison ("&&" Comparison)*

Comparison ::= Additive (ComparisonOp Additive)*

ComparisonOp ::= "<=" | ">=" | "==" | "!=" | "<" | ">"

Additive ::= Multiplicative (AddOp Multiplicative)*

AddOp ::= "+" | "-"

Multiplicative ::= Unary (MulOp Unary)*

MulOp ::= "*" | "/" | "%"

Unary ::= UnaryOp Unary | Postfix

UnaryOp ::= "-" | "!"

Postfix ::= Primary IndexAccess* PostfixOp?

IndexAccess ::= "[" SpaceOrComments Expression SpaceOrComments "]"

PostfixOp ::= "++" | "--"

Primary ::= FunctionCall | BoolLiteral | CharLiteral | StringLiteral | ListLiteral | FloatLiteral | IntLiteral | ParenExpr | Identifier

FunctionCall ::= Identifier "(" SpaceOrComments (Expression ("," SpaceOrComments Expression)*)? SpaceOrComments ")"

BoolLiteral ::= "true" | "false"

CharLiteral ::= "'" CharContent "'"

CharContent ::= EscapeChar | (Char - '\'' - '\\')

EscapeChar ::= "\\" ("n" | "t" | "\\" | "\"" | "'" | "r" | "0" | Char)

StringLiteral ::= '"' StringSegment* '"'

StringSegment ::= InterpolatedExpr | StringTextChar+

InterpolatedExpr ::= "{" SpaceOrComments Expression SpaceOrComments "}"

StringTextChar ::= EscapeChar | (Char - '"' - '{' - '\\')

ListLiteral ::= "[" SpaceOrComments (Expression ("," SpaceOrComments Expression)*)? SpaceOrComments "]"

FloatLiteral ::= Digit+ "." Digit+

IntLiteral ::= Digit+

ParenExpr ::= "(" SpaceOrComments Expression SpaceOrComments ")"
```

---

## Types

```bnf
Type ::= BasicType | PointerType | ListType | "nothing"

BasicType ::= "int" | "float" | "bool" | "char" | "string"

PointerType ::= "pointew"

ListType ::= "list" Space Type
```

### Type Descriptions

| Type | Description | Example |
|------|-------------|---------|
| `int` | 64-bit signed integer | `42`, `-17`, `0` |
| `float` | 64-bit floating point | `3.14`, `-0.5` |
| `bool` | Boolean value | `true`, `false` |
| `char` | Single character | `'a'`, `'\n'`, `'0'` |
| `string` | Character string | `"hello"`, `"line\n"` |
| `pointew` | Memory pointer (for heap operations) | Result of `mawwoc()` |
| `list Type` | Typed list | `list int`, `list string` |
| `nothing` | No return value / void | Used in function signatures |

---

## Memory Operations

The language provides manual memory management with heap allocation:

```bnf
MemoryAlloc ::= "mawwoc" "(" Expression ")"

MemoryFree ::= "fwee" "(" Expression ")"

MemoryRead ::= "memwead" "(" Expression "," Expression ")"

MemoryWrite ::= "memwwite" "(" Expression "," Expression "," Expression ")"
```

### Memory Functions

| Function | Signature | Description |
|----------|-----------|-------------|
| `mawwoc(size)` | `int -> pointew` | Allocates `size` cells on the heap, returns pointer |
| `fwee(ptr)` | `pointew -> nothing` | Frees memory at pointer |
| `memwead(ptr, idx)` | `pointew, int -> int` | Reads value at `ptr + idx` |
| `memwwite(ptr, idx, val)` | `pointew, int, int -> nothing` | Writes `val` at `ptr + idx` |

### Memory Example

```uwu
>.< Allocate an array of 10 integers
pointew arr = mawwoc(10)

>.< Write values
loop i from 0 to 10
~ memwwite(arr, i, i * 2)
noloop

>.< Read values
loop i from 0 to 10
~ int val = memwead(arr, i)
~ show val
~ show "\n"
noloop

>.< Free memory
fwee(arr)
```

---

## Identifiers and Lexical Elements

```bnf
Identifier ::= Letter (AlphaNum | "_")*

Letter ::= [a-zA-Z]

AlphaNum ::= Letter | Digit

Digit ::= [0-9]

Space ::= SpaceChar+

SpaceChar ::= " " | "\t"

SpaceOrComments ::= (SpaceChar | Newline | Comment)*

Newline ::= "\n" | "\r\n"

Comment ::= SingleLineComment | MultiLineComment

SingleLineComment ::= ">.<" (Char - '\n')* '\n'?

MultiLineComment ::= "<.<" (Char* - ">.>") ">.>"

EOF ::= End of input
```

---

## Built-in Functions

### I/O Functions

| Function | Signature | Description |
|----------|-----------|-------------|
| `show(expr)` | `any -> nothing` | Prints expression to stdout |
| `input()` | `nothing -> string` | Reads a line from stdin |

### String Functions

| Function | Signature | Description |
|----------|-----------|-------------|
| `len(str)` | `string -> int` | Returns length of string |
| `tostr(val)` | `any -> string` | Converts value to string |
| `toint(str)` | `string -> int` | Parses string as integer |
| `tofloat(str)` | `string -> float` | Parses string as float |
| `ord(char)` | `char -> int` | Returns ASCII code of character |
| `chr(int)` | `int -> char` | Returns character from ASCII code |

### List Functions

| Function | Signature | Description |
|----------|-----------|-------------|
| `len(list)` | `list T -> int` | Returns length of list |
| `head(list)` | `list T -> T` | Returns first element |
| `tail(list)` | `list T -> list T` | Returns list without first element |
| `append(list, elem)` | `list T, T -> list T` | Appends element to list |
| `concat(list1, list2)` | `list T, list T -> list T` | Concatenates two lists |

### Math Functions

| Function | Signature | Description |
|----------|-----------|-------------|
| `sqrt(x)` | `float -> float` | Square root |
| `pow(x, y)` | `float, float -> float` | Power function |
| `abs(x)` | `int -> int` | Absolute value |
| `floor(x)` | `float -> int` | Floor function |
| `ceil(x)` | `float -> int` | Ceiling function |
| `round(x)` | `float -> int` | Round to nearest integer |
| `random()` | `nothing -> int` | Random integer |
| `randomRange(min, max)` | `int, int -> int` | Random integer in range |

### Type Functions

| Function | Signature | Description |
|----------|-----------|-------------|
| `typeof(expr)` | `any -> string` | Returns type name as string |
| `isint(expr)` | `any -> bool` | Checks if value is integer |
| `isfloat(expr)` | `any -> bool` | Checks if value is float |
| `isstring(expr)` | `any -> bool` | Checks if value is string |
| `isbool(expr)` | `any -> bool` | Checks if value is boolean |
| `islist(expr)` | `any -> bool` | Checks if value is list |

---

## Special Variables

When a program is run with command-line arguments, special variables are available:

| Variable | Type | Description |
|----------|------|-------------|
| `argc` | `int` | Number of command-line arguments |
| `argv` | `list string` | List of command-line arguments |

### Usage Example

```uwu
>.< Access command line arguments
fun main nothing -> int
~ if argc < 1
~   show "Usage: program <arg>\n"
~   push 84
~ else
~   string first_arg = argv[0]
~   show "First argument: "
~   show first_arg
~   show "\n"
~   push 0
~ noif
nofun

~ main()
```

Run with:
```bash
./glados program.uwu "argument1" "argument2"
```

---

## Operator Precedence

The grammar respects the following operator precedence (lowest to highest):

| Priority | Operators | Associativity | Description |
|----------|-----------|---------------|-------------|
| 1 | `\|\|` | Left | Logical OR |
| 2 | `&&` | Left | Logical AND |
| 3 | `<`, `>`, `<=`, `>=`, `==`, `!=` | Non-associative | Comparison |
| 4 | `+`, `-` | Left | Addition, Subtraction |
| 5 | `*`, `/`, `%` | Left | Multiplication, Division, Modulo |
| 6 | `-`, `!` | Prefix | Unary negation, Logical NOT |
| 7 | `++`, `--` | Postfix | Increment, Decrement |
| 8 | `[]` | Left | Index access |
| 9 | `()` | Left | Function call |

---

## Examples

### Simple Function

```uwu
fun add int a, int b -> int
~ int result = a + b
~ push result
nofun

~ int sum = add(3, 4)
~ show sum
~ show "\n"
```

### Loop with Condition (While)

```uwu
~ int i = 0
~ loop if i < 10
~   show i
~   show "\n"
~   i += 1
~ noloop
```

### Loop with Range (For)

```uwu
~ loop i from 0 to 10
~   show i
~   show "\n"
~ noloop
```

### Loop with Each (ForEach)

```uwu
~ list int numbers = [1, 2, 3, 4, 5]
~ loop each n in numbers
~   show n
~   show "\n"
~ noloop
```

### Conditional with Else-If

```uwu
fun grade int score -> string
~ if score >= 90
~   push "A"
~ elif score >= 80
~   push "B"
~ elif score >= 70
~   push "C"
~ elif score >= 60
~   push "D"
~ else
~   push "F"
~ noif
nofun
```

### String Interpolation

```uwu
~ string name = "World"
~ int age = 42
~ show "Hello {name}, you are {age} years old!\n"
```

### List Operations

```uwu
~ list int nums = [1, 2, 3]
~ nums = append(nums, 4)
~ int first = head(nums)
~ list int rest = tail(nums)
~ int length = len(nums)
```

### Character Operations

```uwu
~ char c = 'A'
~ int code = ord(c)      >.< 65
~ char back = chr(code)  >.< 'A'
~ show code
~ show "\n"
```

### Index Access

```uwu
~ string text = "Hello"
~ char first = text[0]     >.< 'H'
~ char last = text[4]      >.< 'o'

~ list int nums = [10, 20, 30]
~ int second = nums[1]     >.< 20
```

### Memory Management (Dynamic Arrays)

```uwu
fun create_array int size -> pointew
~ pointew arr = mawwoc(size)
~ loop i from 0 to size
~   memwwite(arr, i, 0)
~ noloop
~ push arr
nofun

fun sum_array pointew arr, int size -> int
~ int total = 0
~ loop i from 0 to size
~   int val = memwead(arr, i)
~   total += val
~ noloop
~ push total
nofun

~ pointew my_array = create_array(5)
~ memwwite(my_array, 0, 10)
~ memwwite(my_array, 1, 20)
~ memwwite(my_array, 2, 30)
~ int sum = sum_array(my_array, 5)
~ show sum
~ fwee(my_array)
```

### Importing from Standard Library

```uwu
bring * from "stdlib/all.uwu"

~ int result = abs(-42)
~ show result
```

### Complex Expression

```uwu
~ int result = (a + b) * (c - d)
~ bool check = x == y && z > 0
```

Expression tree for `(a + b) * (c - d) && x == y`:

```
        &&
       /  \
      *    ==
     / \  / \
    +   - x  y
   / \ / \
  a  b c  d
```

---

## Comments

### Single-line Comments

```uwu
>.< This is a single-line comment
~ int x = 42  >.< Inline comment
```

### Multi-line Comments

```uwu
<.<
This is a
multi-line comment
>.>
~ int x = 42
```

---

## Control Flow Keywords

| Keyword | Description |
|---------|-------------|
| `if` | Starts conditional block |
| `elif` / `else if` | Alternative condition |
| `else` | Default branch |
| `noif` | Ends conditional block |
| `loop if` | While loop |
| `loop ... from ... to` | For loop with range |
| `loop each ... in` | ForEach loop |
| `noloop` | Ends loop block |
| `stop` | Breaks out of loop (like `break`) |
| `skip` | Skips to next iteration (like `continue`) |
| `push` | Returns value from function |

---

## Syntactic Sugar

The language supports several equivalent syntactic forms:

### Single-line Functions

```uwu
fun add int a, int b -> int ~ push a + b nofun
```

Equivalent to:

```uwu
fun add int a, int b -> int
~ push a + b
nofun
```

### Else-If Variants

```uwu
~ elif condition
```

Equivalent to:

```uwu
~ else if condition
```

### Compound Assignment

```uwu
~ x += 5
```

Equivalent to:

```uwu
~ x = x + 5
```

---

## File Extension

GLaDOS source files use the `.uwu` extension.

---

## Execution

```bash
# Run a .uwu file
./glados program.uwu

# Run with arguments
./glados program.uwu "arg1" "arg2"

# Compile to bytecode
./glados -c program.uwu -o program.gbc

# Run bytecode
./glados program.gbc
```