# UwU Standard Library

The UwU Standard Library (stdlib) provides a collection of commonly used functions for UwU programs.

## Modules

### 📐 math.uwu
Mathematical functions and operations.

| Function | Description |
|----------|-------------|
| `abs(n)` | Returns the absolute value of an integer |
| `min(a, b)` | Returns the minimum of two integers |
| `max(a, b)` | Returns the maximum of two integers |
| `min3(a, b, c)` | Returns the minimum of three integers |
| `max3(a, b, c)` | Returns the maximum of three integers |
| `pow(base, exp)` | Returns base raised to the power of exp |
| `factorial(n)` | Returns n! |
| `gcd(a, b)` | Returns the greatest common divisor |
| `lcm(a, b)` | Returns the least common multiple |
| `is_even(n)` | Checks if n is even |
| `is_odd(n)` | Checks if n is odd |
| `clamp(value, min, max)` | Clamps value between min and max |
| `sign(n)` | Returns the sign of n (-1, 0, or 1) |
| `isqrt(n)` | Returns the integer square root |

### 📝 string.uwu
String manipulation functions.

| Function | Description |
|----------|-------------|
| `strlen(str)` | Returns the length of a string |
| `is_whitespace(c)` | Checks if c is whitespace |
| `is_digit(c)` | Checks if c is a digit |
| `is_lower(c)` | Checks if c is lowercase |
| `is_upper(c)` | Checks if c is uppercase |
| `is_alpha(c)` | Checks if c is a letter |
| `is_alnum(c)` | Checks if c is alphanumeric |
| `to_upper(c)` | Converts c to uppercase |
| `to_lower(c)` | Converts c to lowercase |
| `char_to_int(c)` | Converts digit char to int |
| `int_to_char(n)` | Converts int to digit char |
| `is_empty(str)` | Checks if string is empty |
| `char_at(str, idx)` | Gets character at index |
| `str_equals(a, b)` | Compares two strings |
| `substr(str, start, len)` | Gets a substring |
| `index_of(str, c)` | Finds first occurrence of char |
| `last_index_of(str, c)` | Finds last occurrence of char |
| `starts_with(str, prefix)` | Checks string prefix |
| `ends_with(str, suffix)` | Checks string suffix |
| `contains_char(str, c)` | Checks if string contains char |
| `reverse_str(str)` | Reverses a string |
| `ltrim(str)` | Trims leading whitespace |
| `rtrim(str)` | Trims trailing whitespace |
| `trim(str)` | Trims both ends |
| `repeat_str(str, n)` | Repeats string n times |
| `count_char(str, c)` | Counts char occurrences |
| `parse_int(str)` | Parses integer from string |
| `int_to_str(n)` | Converts integer to string |

### 📋 list.uwu
List manipulation functions for `list int` type.

| Function | Description |
|----------|-------------|
| `list_len(lst)` | Returns the length of a list |
| `list_is_empty(lst)` | Checks if list is empty |
| `list_head(lst)` | Gets the first element |
| `list_last(lst)` | Gets the last element |
| `list_index_of(lst, val)` | Finds index of value |
| `list_contains(lst, val)` | Checks if list contains value |
| `list_sum(lst)` | Returns sum of all elements |
| `list_product(lst)` | Returns product of all elements |
| `list_min(lst)` | Returns minimum element |
| `list_max(lst)` | Returns maximum element |
| `list_average(lst)` | Returns average of elements |
| `list_count(lst, val)` | Counts value occurrences |
| `list_range(start, end)` | Creates a range list |
| `list_reverse(lst)` | Reverses a list |
| `list_take(lst, n)` | Takes first n elements |
| `list_drop(lst, n)` | Drops first n elements |
| `list_slice(lst, start, end)` | Gets a slice of the list |
| `list_all_equal(lst)` | Checks if all elements are equal |

### 🖨️ io.uwu
Input/Output utility functions.

| Function | Description |
|----------|-------------|
| `println()` | Prints a newline |
| `print_int(n)` | Prints integer with newline |
| `print_str(str)` | Prints string with newline |
| `print_char(c)` | Prints char with newline |
| `print_bool(b)` | Prints boolean as "true"/"false" |
| `print_newlines(n)` | Prints n newlines |
| `print_repeat(str, n)` | Prints string n times |
| `print_line(width)` | Prints a line of dashes |
| `print_line_char(width, c)` | Prints a line of char c |
| `print_indent(spaces)` | Prints indentation spaces |
| `print_list(lst)` | Prints a list with formatting |
| `print_box(text)` | Prints text in a box |

### 💾 memory.uwu
Memory management functions.

| Function | Description |
|----------|-------------|
| `calloc(size)` | Allocates and zeros memory |
| `memfill(ptr, size, val)` | Fills memory with value |
| `memcopy(src, dest, size)` | Copies memory regions |
| `memswap(ptr, idx1, idx2)` | Swaps two values |
| `memfind(ptr, size, val)` | Finds value in memory |
| `memcount(ptr, size, val)` | Counts value occurrences |
| `memsum(ptr, size)` | Sums all values |
| `memmin(ptr, size)` | Finds minimum value |
| `memmax(ptr, size)` | Finds maximum value |
| `memreverse(ptr, size)` | Reverses memory contents |
| `memsort(ptr, size)` | Sorts memory (ascending) |
| `mem_is_sorted(ptr, size)` | Checks if memory is sorted |
| `malloc2d(rows, cols)` | Allocates 2D array |
| `get2d(ptr, cols, row, col)` | Gets 2D array value |
| `set2d(ptr, cols, row, col, val)` | Sets 2D array value |

### ⚙️ algorithm.uwu
Common algorithms and utilities.

| Function | Description |
|----------|-------------|
| `binary_search(lst, target)` | Binary search (returns index or -1) |
| `linear_search(lst, target)` | Linear search (returns index or -1) |
| `bubble_sort(lst)` | Bubble sort (ascending) |
| `selection_sort(lst)` | Selection sort (ascending) |
| `insertion_sort(lst)` | Insertion sort (ascending) |
| `is_sorted(lst)` | Checks if list is sorted (asc) |
| `is_sorted_desc(lst)` | Checks if list is sorted (desc) |
| `fibonacci(n)` | Returns nth Fibonacci number |
| `fibonacci_seq(n)` | Generates n Fibonacci numbers |
| `is_prime(n)` | Checks if n is prime |
| `primes_up_to(n)` | Generates primes up to n |
| `count_primes(n)` | Counts primes up to n |
| `divisors(n)` | Returns all divisors of n |
| `count_divisors(n)` | Counts divisors of n |

## Usage

Import functions from the stdlib using the `bring` keyword:

```uwu
>.< Import specific functions
bring abs, min, max from stdlib/math.uwu

>.< Import all functions from a module
bring * from stdlib/string.uwu

>.< Use the functions
~ int result = abs(-42)
~ show result
~ show '\n'
```

## Example

```uwu
bring * from stdlib/math.uwu
bring * from stdlib/io.uwu
bring * from stdlib/algorithm.uwu

fun main nothing -> int
~ print_str("Testing the UwU Standard Library!")
~ print_line(40)
~
~ >.< Math examples
~ int a = abs(-15)
~ print_str("abs(-15) = ")
~ print_int(a)
~
~ int f = factorial(5)
~ print_str("factorial(5) = ")
~ print_int(f)
~
~ >.< Algorithm examples
~ int fib = fibonacci(10)
~ print_str("fibonacci(10) = ")
~ print_int(fib)
~
~ bool prime = is_prime(17)
~ print_str("is_prime(17) = ")
~ print_bool(prime)
~
~ print_line(40)
~ print_str("Done!")
~ push 0
nofun
```
