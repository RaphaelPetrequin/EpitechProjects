# GLaDOS Standard Library

The GLaDOS standard library provides common functions for math, string manipulation, I/O, and more.

---

## Importing the Standard Library

### Import Everything

```uwu
bring * from "stdlib/all.uwu"
```

### Import Specific Modules

```uwu
bring * from "stdlib/math.uwu"
bring * from "stdlib/string.uwu"
bring * from "stdlib/io.uwu"
bring * from "stdlib/list.uwu"
bring * from "stdlib/memory.uwu"
bring * from "stdlib/algorithm.uwu"
```

### Import Specific Functions

```uwu
bring abs, min, max from "stdlib/math.uwu"
bring strlen, strcmp from "stdlib/string.uwu"
```

---

## Math Module (`stdlib/math.uwu`)

### Basic Operations

| Function | Signature | Description |
|----------|-----------|-------------|
| `abs(x)` | `int -> int` | Absolute value |
| `min(a, b)` | `int, int -> int` | Minimum of two values |
| `max(a, b)` | `int, int -> int` | Maximum of two values |
| `min3(a, b, c)` | `int, int, int -> int` | Minimum of three values |
| `max3(a, b, c)` | `int, int, int -> int` | Maximum of three values |
| `clamp(x, lo, hi)` | `int, int, int -> int` | Clamp value to range |

### Power and Roots

| Function | Signature | Description |
|----------|-----------|-------------|
| `pow(base, exp)` | `int, int -> int` | Integer power |
| `sqrt_int(x)` | `int -> int` | Integer square root |

### Division

| Function | Signature | Description |
|----------|-----------|-------------|
| `div(a, b)` | `int, int -> int` | Integer division |
| `mod(a, b)` | `int, int -> int` | Modulo operation |
| `divmod(a, b)` | `int, int -> list int` | Returns [quotient, remainder] |

### Predicates

| Function | Signature | Description |
|----------|-----------|-------------|
| `is_even(x)` | `int -> bool` | Check if even |
| `is_odd(x)` | `int -> bool` | Check if odd |
| `is_positive(x)` | `int -> bool` | Check if positive |
| `is_negative(x)` | `int -> bool` | Check if negative |
| `is_zero(x)` | `int -> bool` | Check if zero |

### Example

```uwu
bring * from "stdlib/math.uwu"

~ int x = abs(-42)          >.< 42
~ int m = min(10, 20)       >.< 10
~ int p = pow(2, 10)        >.< 1024
~ int c = clamp(150, 0, 100) >.< 100
~ bool even = is_even(42)   >.< true
```

---

## String Module (`stdlib/string.uwu`)

### Length and Access

| Function | Signature | Description |
|----------|-----------|-------------|
| `strlen(s)` | `string -> int` | String length |
| `char_at(s, i)` | `string, int -> char` | Character at index |
| `is_empty(s)` | `string -> bool` | Check if empty |

### Comparison

| Function | Signature | Description |
|----------|-----------|-------------|
| `strcmp(a, b)` | `string, string -> int` | Compare strings (-1, 0, 1) |
| `str_equals(a, b)` | `string, string -> bool` | Check equality |

### Search

| Function | Signature | Description |
|----------|-----------|-------------|
| `str_find(s, c)` | `string, char -> int` | Find first occurrence (-1 if not found) |
| `str_contains(s, c)` | `string, char -> bool` | Check if contains character |
| `str_count(s, c)` | `string, char -> int` | Count occurrences |

### Extraction

| Function | Signature | Description |
|----------|-----------|-------------|
| `substr(s, start, len)` | `string, int, int -> string` | Extract substring |
| `str_first(s)` | `string -> char` | First character |
| `str_last(s)` | `string -> char` | Last character |

### Transformation

| Function | Signature | Description |
|----------|-----------|-------------|
| `str_reverse(s)` | `string -> string` | Reverse string |
| `str_repeat(s, n)` | `string, int -> string` | Repeat string n times |
| `str_concat(a, b)` | `string, string -> string` | Concatenate strings |

### Character Classification

| Function | Signature | Description |
|----------|-----------|-------------|
| `is_digit(c)` | `char -> bool` | Check if digit (0-9) |
| `is_alpha(c)` | `char -> bool` | Check if letter (a-z, A-Z) |
| `is_alnum(c)` | `char -> bool` | Check if alphanumeric |
| `is_space(c)` | `char -> bool` | Check if whitespace |
| `is_upper(c)` | `char -> bool` | Check if uppercase |
| `is_lower(c)` | `char -> bool` | Check if lowercase |

### Character Conversion

| Function | Signature | Description |
|----------|-----------|-------------|
| `to_upper(c)` | `char -> char` | Convert to uppercase |
| `to_lower(c)` | `char -> char` | Convert to lowercase |
| `digit_to_int(c)` | `char -> int` | Convert digit char to int |
| `int_to_digit(n)` | `int -> char` | Convert int to digit char |

### Example

```uwu
bring * from "stdlib/string.uwu"

~ string s = "Hello, World!"
~ int length = strlen(s)           >.< 13
~ char first = char_at(s, 0)       >.< 'H'
~ bool has_o = str_contains(s, 'o') >.< true
~ string rev = str_reverse(s)      >.< "!dlroW ,olleH"
~ string sub = substr(s, 0, 5)     >.< "Hello"
```

---

## I/O Module (`stdlib/io.uwu`)

### Output

| Function | Signature | Description |
|----------|-----------|-------------|
| `print(s)` | `string -> nothing` | Print string |
| `println(s)` | `string -> nothing` | Print string with newline |
| `print_int(n)` | `int -> nothing` | Print integer |
| `print_bool(b)` | `bool -> nothing` | Print boolean |
| `print_char(c)` | `char -> nothing` | Print character |
| `newline()` | `nothing -> nothing` | Print newline |

### Input

| Function | Signature | Description |
|----------|-----------|-------------|
| `read_line()` | `nothing -> string` | Read line from stdin |
| `read_int()` | `nothing -> int` | Read and parse integer |

### Example

```uwu
bring * from "stdlib/io.uwu"

~ println("What is your name?")
~ string name = read_line()
~ print("Hello, ")
~ println(name)
```

---

## List Module (`stdlib/list.uwu`)

### Basic Operations

| Function | Signature | Description |
|----------|-----------|-------------|
| `list_len(lst)` | `list T -> int` | List length |
| `list_empty(lst)` | `list T -> bool` | Check if empty |
| `list_head(lst)` | `list T -> T` | First element |
| `list_tail(lst)` | `list T -> list T` | List without first element |
| `list_last(lst)` | `list T -> T` | Last element |

### Modification

| Function | Signature | Description |
|----------|-----------|-------------|
| `list_append(lst, x)` | `list T, T -> list T` | Append element |
| `list_prepend(lst, x)` | `list T, T -> list T` | Prepend element |
| `list_concat(a, b)` | `list T, list T -> list T` | Concatenate lists |

### Access

| Function | Signature | Description |
|----------|-----------|-------------|
| `list_get(lst, i)` | `list T, int -> T` | Get element at index |
| `list_set(lst, i, x)` | `list T, int, T -> list T` | Set element at index |

### Search

| Function | Signature | Description |
|----------|-----------|-------------|
| `list_contains(lst, x)` | `list int, int -> bool` | Check if contains element |
| `list_find(lst, x)` | `list int, int -> int` | Find index of element |

### Transformation

| Function | Signature | Description |
|----------|-----------|-------------|
| `list_reverse(lst)` | `list T -> list T` | Reverse list |
| `list_take(lst, n)` | `list T, int -> list T` | Take first n elements |
| `list_drop(lst, n)` | `list T, int -> list T` | Drop first n elements |

### Example

```uwu
bring * from "stdlib/list.uwu"

~ list int nums = [1, 2, 3, 4, 5]
~ int length = list_len(nums)      >.< 5
~ int first = list_head(nums)      >.< 1
~ list int rest = list_tail(nums)  >.< [2, 3, 4, 5]
~ nums = list_append(nums, 6)      >.< [1, 2, 3, 4, 5, 6]
~ list int rev = list_reverse(nums)
```

---

## Memory Module (`stdlib/memory.uwu`)

### Allocation

| Function | Signature | Description |
|----------|-----------|-------------|
| `alloc(size)` | `int -> pointew` | Allocate memory |
| `free(ptr)` | `pointew -> nothing` | Free memory |
| `realloc(ptr, old, new)` | `pointew, int, int -> pointew` | Reallocate with new size |

### Read/Write

| Function | Signature | Description |
|----------|-----------|-------------|
| `mem_read(ptr, idx)` | `pointew, int -> int` | Read from memory |
| `mem_write(ptr, idx, val)` | `pointew, int, int -> nothing` | Write to memory |

### Utilities

| Function | Signature | Description |
|----------|-----------|-------------|
| `mem_fill(ptr, size, val)` | `pointew, int, int -> nothing` | Fill memory with value |
| `mem_copy(src, dst, size)` | `pointew, pointew, int -> nothing` | Copy memory |
| `mem_zero(ptr, size)` | `pointew, int -> nothing` | Zero out memory |

### Example

```uwu
bring * from "stdlib/memory.uwu"

~ pointew arr = alloc(10)
~ mem_zero(arr, 10)
~ mem_write(arr, 0, 42)
~ int val = mem_read(arr, 0)  >.< 42
~ free(arr)
```

---

## Algorithm Module (`stdlib/algorithm.uwu`)

### Sorting

| Function | Signature | Description |
|----------|-----------|-------------|
| `sort(lst)` | `list int -> list int` | Sort list (ascending) |
| `sort_desc(lst)` | `list int -> list int` | Sort list (descending) |

### Aggregation

| Function | Signature | Description |
|----------|-----------|-------------|
| `sum(lst)` | `list int -> int` | Sum of elements |
| `product(lst)` | `list int -> int` | Product of elements |
| `list_min(lst)` | `list int -> int` | Minimum element |
| `list_max(lst)` | `list int -> int` | Maximum element |

### Example

```uwu
bring * from "stdlib/algorithm.uwu"

~ list int nums = [3, 1, 4, 1, 5, 9, 2, 6]
~ list int sorted = sort(nums)     >.< [1, 1, 2, 3, 4, 5, 6, 9]
~ int total = sum(nums)            >.< 31
~ int minimum = list_min(nums)     >.< 1
~ int maximum = list_max(nums)     >.< 9
```

---

## Complete Example

```uwu
>.< Import everything
bring * from "stdlib/all.uwu"

fun main nothing -> int
~ >.< Math examples
~ int x = abs(-42)
~ println("Absolute value of -42: {x}")
~
~ >.< String examples
~ string greeting = "Hello, World!"
~ int length = strlen(greeting)
~ println("Length of greeting: {length}")
~
~ >.< List examples
~ list int numbers = [5, 2, 8, 1, 9]
~ list int sorted = sort(numbers)
~ print("Sorted: ")
~ loop each n in sorted
~   print_int(n)
~   print(" ")
~ noloop
~ newline()
~
~ >.< Memory example
~ pointew buffer = alloc(100)
~ mem_fill(buffer, 100, 0)
~ mem_write(buffer, 0, 42)
~ int val = mem_read(buffer, 0)
~ println("Memory value: {val}")
~ free(buffer)
~
~ push 0
nofun

~ main()
```