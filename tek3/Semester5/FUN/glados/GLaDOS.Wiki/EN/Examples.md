# GLaDOS Programming Examples

This document provides comprehensive examples of GLaDOS programs.

---

## Table of Contents

1. [Hello World](#hello-world)
2. [Variables and Types](#variables-and-types)
3. [Functions](#functions)
4. [Control Flow](#control-flow)
5. [Loops](#loops)
6. [Lists](#lists)
7. [Strings](#strings)
8. [Memory Management](#memory-management)
9. [Command Line Arguments](#command-line-arguments)
10. [Complete Programs](#complete-programs)

---

## Hello World

### Basic

```uwu
~ show "Hello, World!\n"
```

### With Function

```uwu
fun main nothing -> int
~ show "Hello, World!\n"
~ push 0
nofun

~ main()
```

---

## Variables and Types

### Integer

```uwu
~ int x = 42
~ int y = -17
~ int z = x + y
~ show z
~ show "\n"
```

### Float

```uwu
~ float pi = 3.14159
~ float radius = 5.0
~ float area = pi * radius * radius
~ show area
~ show "\n"
```

### Boolean

```uwu
~ bool is_valid = true
~ bool is_empty = false
~ bool result = is_valid && !is_empty
~ show result
~ show "\n"
```

### Character

```uwu
~ char letter = 'A'
~ char newline = '\n'
~ char tab = '\t'
~ show letter
~ show newline
```

### String

```uwu
~ string greeting = "Hello"
~ string name = "World"
~ string message = greeting + ", " + name + "!"
~ show message
~ show "\n"
```

### String Interpolation

```uwu
~ string name = "Alice"
~ int age = 25
~ show "Hello {name}, you are {age} years old!\n"
```

---

## Functions

### Basic Function

```uwu
fun greet string name -> nothing
~ show "Hello, "
~ show name
~ show "!\n"
nofun

~ greet("World")
```

### Function with Return Value

```uwu
fun add int a, int b -> int
~ push a + b
nofun

~ int result = add(3, 4)
~ show result
~ show "\n"
```

### Multiple Parameters

```uwu
fun calculate int a, int b, int c -> int
~ int temp = a + b
~ int result = temp * c
~ push result
nofun

~ show calculate(2, 3, 4)  >.< Output: 20
```

### Recursive Function

```uwu
fun factorial int n -> int
~ if n <= 1
~   push 1
~ else
~   int sub = n - 1
~   int rest = factorial(sub)
~   push n * rest
~ noif
nofun

~ show factorial(5)  >.< Output: 120
~ show "\n"
```

### One-Line Function

```uwu
fun double int x -> int ~ push x * 2 nofun
fun square int x -> int ~ push x * x nofun

~ show double(21)   >.< 42
~ show "\n"
~ show square(7)    >.< 49
~ show "\n"
```

---

## Control Flow

### If Statement

```uwu
~ int x = 10
~ if x > 5
~   show "x is greater than 5\n"
~ noif
```

### If-Else

```uwu
~ int age = 18
~ if age >= 18
~   show "You are an adult\n"
~ else
~   show "You are a minor\n"
~ noif
```

### If-Elif-Else

```uwu
fun get_grade int score -> string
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

~ show get_grade(85)  >.< Output: B
~ show "\n"
```

### Nested Conditions

```uwu
~ int x = 10
~ int y = 20
~ if x > 0
~   if y > 0
~     show "Both positive\n"
~   else
~     show "Only x positive\n"
~   noif
~ else
~   show "x is not positive\n"
~ noif
```

---

## Loops

### While Loop

```uwu
~ int i = 0
~ loop if i < 5
~   show i
~   show "\n"
~   i += 1
~ noloop
```

### For Loop (Range)

```uwu
~ loop i from 0 to 5
~   show i
~   show "\n"
~ noloop
```

### ForEach Loop

```uwu
~ list int numbers = [1, 2, 3, 4, 5]
~ loop each n in numbers
~   show n
~   show "\n"
~ noloop
```

### Break (stop)

```uwu
~ loop i from 0 to 100
~   if i == 5
~     stop
~   noif
~   show i
~   show "\n"
~ noloop
>.< Output: 0 1 2 3 4
```

### Continue (skip)

```uwu
~ loop i from 0 to 10
~   if i % 2 == 0
~     skip
~   noif
~   show i
~   show "\n"
~ noloop
>.< Output: 1 3 5 7 9
```

### Nested Loops

```uwu
~ loop i from 0 to 3
~   loop j from 0 to 3
~     show "("
~     show i
~     show ","
~     show j
~     show ") "
~   noloop
~   show "\n"
~ noloop
```

---

## Lists

### Creating Lists

```uwu
~ list int numbers = [1, 2, 3, 4, 5]
~ list string words = ["hello", "world"]
~ list bool flags = [true, false, true]
~ list int empty = []
```

### Accessing Elements

```uwu
~ list int nums = [10, 20, 30, 40, 50]
~ int first = nums[0]      >.< 10
~ int third = nums[2]      >.< 30
~ int last = nums[4]       >.< 50
~ show first
~ show "\n"
```

### List Length

```uwu
~ list int nums = [1, 2, 3]
~ int length = len(nums)
~ show length  >.< 3
~ show "\n"
```

### Appending Elements

```uwu
~ list int nums = [1, 2, 3]
~ nums = append(nums, 4)
~ nums = append(nums, 5)
>.< nums is now [1, 2, 3, 4, 5]
```

### Head and Tail

```uwu
~ list int nums = [1, 2, 3, 4, 5]
~ int first = head(nums)        >.< 1
~ list int rest = tail(nums)    >.< [2, 3, 4, 5]
```

### Iterating Over Lists

```uwu
~ list string fruits = ["apple", "banana", "cherry"]
~ loop each fruit in fruits
~   show fruit
~   show "\n"
~ noloop
```

---

## Strings

### Basic Operations

```uwu
~ string s = "Hello, World!"
~ int length = len(s)
~ show "Length: "
~ show length
~ show "\n"
```

### Character Access

```uwu
~ string s = "Hello"
~ char first = s[0]   >.< 'H'
~ char last = s[4]    >.< 'o'
~ show first
~ show "\n"
```

### String Concatenation

```uwu
~ string a = "Hello"
~ string b = "World"
~ string c = a + ", " + b + "!"
~ show c  >.< Hello, World!
~ show "\n"
```

### Iterating Over Characters

```uwu
~ string word = "Hello"
~ int i = 0
~ int length = len(word)
~ loop if i < length
~   char c = word[i]
~   show c
~   show " "
~   i += 1
~ noloop
~ show "\n"
>.< Output: H e l l o
```

### Character to Integer

```uwu
~ char c = 'A'
~ int code = ord(c)   >.< 65
~ show code
~ show "\n"

~ int code2 = 66
~ char letter = chr(code2)  >.< 'B'
~ show letter
~ show "\n"
```

---

## Memory Management

### Allocating Memory

```uwu
~ pointew arr = mawwoc(10)  >.< Allocate 10 cells
```

### Writing to Memory

```uwu
~ pointew arr = mawwoc(5)
~ memwwite(arr, 0, 100)
~ memwwite(arr, 1, 200)
~ memwwite(arr, 2, 300)
~ memwwite(arr, 3, 400)
~ memwwite(arr, 4, 500)
```

### Reading from Memory

```uwu
~ pointew arr = mawwoc(5)
~ memwwite(arr, 0, 42)
~ int value = memwead(arr, 0)
~ show value  >.< 42
~ show "\n"
```

### Freeing Memory

```uwu
~ pointew arr = mawwoc(10)
~ >.< ... use the memory ...
~ fwee(arr)
```

### Complete Memory Example

```uwu
fun sum_array pointew arr, int size -> int
~ int total = 0
~ loop i from 0 to size
~   int val = memwead(arr, i)
~   total += val
~ noloop
~ push total
nofun

fun main nothing -> int
~ int size = 5
~ pointew numbers = mawwoc(size)
~
~ >.< Initialize with values
~ loop i from 0 to size
~   memwwite(numbers, i, i * 10)
~ noloop
~
~ >.< Calculate sum
~ int total = sum_array(numbers, size)
~ show "Sum: "
~ show total
~ show "\n"
~
~ >.< Clean up
~ fwee(numbers)
~ push 0
nofun

~ main()
```

---

## Command Line Arguments

### Accessing Arguments

```uwu
fun main nothing -> int
~ show "Number of arguments: "
~ show argc
~ show "\n"
~
~ if argc > 0
~   show "First argument: "
~   show argv[0]
~   show "\n"
~ noif
~
~ push 0
nofun

~ main()
```

### Processing All Arguments

```uwu
fun main nothing -> int
~ show "Arguments:\n"
~ loop i from 0 to argc
~   show "  ["
~   show i
~   show "] = "
~   show argv[i]
~   show "\n"
~ noloop
~ push 0
nofun

~ main()
```

### Usage with Validation

```uwu
fun print_usage nothing -> nothing
~ show "Usage: program <name> <age>\n"
~ show "  name: Your name (string)\n"
~ show "  age: Your age (number)\n"
nofun

fun main nothing -> int
~ if argc < 2
~   print_usage()
~   push 84
~ else
~   string name = argv[0]
~   string age_str = argv[1]
~   int age = toint(age_str)
~   show "Hello {name}, you are {age} years old!\n"
~   push 0
~ noif
nofun

~ main()
```

---

## Complete Programs

### FizzBuzz

```uwu
fun fizzbuzz int n -> nothing
~ loop i from 1 to n + 1
~   bool div3 = i % 3 == 0
~   bool div5 = i % 5 == 0
~   if div3 && div5
~     show "FizzBuzz"
~   elif div3
~     show "Fizz"
~   elif div5
~     show "Buzz"
~   else
~     show i
~   noif
~   show "\n"
~ noloop
nofun

~ fizzbuzz(20)
```

### Fibonacci

```uwu
fun fibonacci int n -> int
~ if n <= 1
~   push n
~ else
~   int a = fibonacci(n - 1)
~   int b = fibonacci(n - 2)
~   push a + b
~ noif
nofun

~ loop i from 0 to 15
~   int fib = fibonacci(i)
~   show "fib("
~   show i
~   show ") = "
~   show fib
~   show "\n"
~ noloop
```

### Bubble Sort

```uwu
fun bubble_sort pointew arr, int size -> nothing
~ loop i from 0 to size
~   loop j from 0 to size - i - 1
~     int a = memwead(arr, j)
~     int b = memwead(arr, j + 1)
~     if a > b
~       memwwite(arr, j, b)
~       memwwite(arr, j + 1, a)
~     noif
~   noloop
~ noloop
nofun

fun print_array pointew arr, int size -> nothing
~ show "["
~ loop i from 0 to size
~   int val = memwead(arr, i)
~   show val
~   if i < size - 1
~     show ", "
~   noif
~ noloop
~ show "]\n"
nofun

fun main nothing -> int
~ int size = 8
~ pointew arr = mawwoc(size)
~
~ >.< Initialize with unsorted values
~ memwwite(arr, 0, 64)
~ memwwite(arr, 1, 34)
~ memwwite(arr, 2, 25)
~ memwwite(arr, 3, 12)
~ memwwite(arr, 4, 22)
~ memwwite(arr, 5, 11)
~ memwwite(arr, 6, 90)
~ memwwite(arr, 7, 42)
~
~ show "Before: "
~ print_array(arr, size)
~
~ bubble_sort(arr, size)
~
~ show "After:  "
~ print_array(arr, size)
~
~ fwee(arr)
~ push 0
nofun

~ main()
```

### Binary Search

```uwu
fun binary_search pointew arr, int size, int target -> int
~ int left = 0
~ int right = size - 1
~ int result = -1
~
~ loop if left <= right
~   int mid = (left + right) / 2
~   int val = memwead(arr, mid)
~   if val == target
~     result = mid
~     left = right + 1  >.< Exit loop
~   elif val < target
~     left = mid + 1
~   else
~     right = mid - 1
~   noif
~ noloop
~
~ push result
nofun

fun main nothing -> int
~ int size = 10
~ pointew arr = mawwoc(size)
~
~ >.< Sorted array: [10, 20, 30, 40, 50, 60, 70, 80, 90, 100]
~ loop i from 0 to size
~   memwwite(arr, i, (i + 1) * 10)
~ noloop
~
~ int target = 50
~ int index = binary_search(arr, size, target)
~
~ if index >= 0
~   show "Found "
~   show target
~   show " at index "
~   show index
~   show "\n"
~ else
~   show "Not found\n"
~ noif
~
~ fwee(arr)
~ push 0
nofun

~ main()
```

### Word Counter

```uwu
fun count_words string text -> int
~ int count = 0
~ bool in_word = false
~ int i = 0
~ int length = len(text)
~
~ loop if i < length
~   char c = text[i]
~   bool is_space = c == ' ' || c == '\n' || c == '\t'
~   if is_space
~     if in_word
~       count += 1
~       in_word = false
~     noif
~   else
~     in_word = true
~   noif
~   i += 1
~ noloop
~
~ if in_word
~   count += 1
~ noif
~
~ push count
nofun

fun main nothing -> int
~ if argc < 1
~   show "Usage: program <text>\n"
~   push 84
~ else
~   string text = argv[0]
~   int words = count_words(text)
~   show "Word count: "
~   show words
~   show "\n"
~   push 0
~ noif
nofun

~ main()
```

---

## Running Examples

```bash
# Run a simple example
./glados examples/hello.uwu

# Run with arguments
./glados examples/wordcount.uwu "This is a test sentence"

# Compile and run
./glados -c examples/fibonacci.uwu -o fibonacci.gbc
./glados fibonacci.gbc

# Compile to native
./glados --native examples/fizzbuzz.uwu -o fizzbuzz
./fizzbuzz
```