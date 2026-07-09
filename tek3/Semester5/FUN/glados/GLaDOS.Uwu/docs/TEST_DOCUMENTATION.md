# GLaDOS Test Documentation

## Overview

This document describes the comprehensive test suites for the GLaDOS UwU language implementation, including tests for the standard library, memory management, UwUgrind profiler, and error message verification.

## Test Suites

### 1. StdlibSpec (Haskell Unit Tests)

**File:** `test/StdlibSpec.hs`

Tests for the UwU Standard Library modules:

#### Math Module (`stdlib/math.uwu`)
- `abs`: Absolute value function
- `min`, `max`: Minimum/maximum of two integers
- `min3`, `max3`: Minimum/maximum of three integers
- `pow`: Power function (base^exp)
- `factorial`: Factorial computation
- `gcd`, `lcm`: Greatest common divisor and least common multiple

#### String Module (`stdlib/string.uwu`)
- `strlen`: String length
- `is_digit`, `is_alpha`, `is_lower`, `is_upper`: Character classification
- `to_upper`, `to_lower`: Case conversion
- `char_to_int`: Character to integer conversion

#### List Module (`stdlib/list.uwu`)
- `list_len`: List length
- `list_head`, `list_last`: First/last element access
- `list_sum`, `list_product`: Aggregation functions
- `list_min`, `list_max`: Extremum functions
- `list_contains`: Element membership test

#### Memory Module (`stdlib/memory.uwu`)
- `calloc`: Allocate and zero-initialize memory
- `memfill`: Fill memory with a value
- `memcopy`: Copy memory between regions
- `memsum`, `memmin`, `memmax`: Memory aggregation
- `memfind`, `memcount`: Memory search operations

#### Algorithm Module (`stdlib/algorithm.uwu`)
- `binary_search`: Binary search in sorted list
- `linear_search`: Linear search in list
- `bubble_sort`: Bubble sort algorithm
- `selection_sort`: Selection sort algorithm

#### I/O Module (`stdlib/io.uwu`)
- `print_int`, `print_str`, `print_bool`: Basic output
- `print_list`: List output

### 2. MemoryLeakSpec (Haskell Unit Tests)

**File:** `test/MemoryLeakSpec.hs`

Tests for memory leak detection:

- **Single Leak Detection**: Detects single unfreed allocation
- **Multiple Leaks Detection**: Detects multiple memory leaks
- **No Leak Scenarios**: Verifies proper cleanup detection
- **Partial Free Scenarios**: Detects leaks when only some allocations are freed
- **Leak Reporting**: Verifies leak report format and content
- **Leak Size Tracking**: Tracks total, current, and peak memory usage
- **Complex Scenarios**: Tests realistic leak patterns

### 3. UwUgrindIntegrationSpec (Haskell Unit Tests)

**File:** `test/UwUgrindIntegrationSpec.hs`

Integration tests for UwUgrind memory profiler:

- **Basic Execution**: Running programs without memory operations
- **Allocation Tracking**: Tracking malloc calls
- **Free Tracking**: Tracking free calls
- **Memory Access Tracking**: Tracking read/write operations
- **Error Detection**: Detecting memory errors
- **Report Generation**: Generating memory reports
- **Output Capture**: Capturing program output
- **Complex Workflows**: Realistic usage patterns

### 4. MemoryErrorMessagesSpec (Haskell Unit Tests)

**File:** `test/MemoryErrorMessagesSpec.hs`

Tests for memory error message formatting:

#### Error Message Formats
| Error Type | Format | Example |
|------------|--------|---------|
| Null Pointer Access | `null pointer access` | `null pointer access` |
| Invalid Pointer | `invalid pointer: <addr>` | `invalid pointer: 999` |
| Double Free | `double free: <addr>` | `double free: 100` |
| Out of Bounds | `out of bounds access at <addr>[<offset>]` | `out of bounds access at 50[10]` |
| Allocation Failed | `allocation failed for size <size>` | `allocation failed for size 0` |
| Use After Free | `use after free: <addr>` | `use after free: 75` |

#### Test Categories
- Error message formatting
- Show instance verification
- Errors in reports
- VM-level error messages
- Error context information
- Verbose error reporting

## UwU Test Files

### 5. Complete Stdlib Tests

**File:** `stdlib/test_stdlib_complete.uwu`

Comprehensive UwU test suite that tests all stdlib modules directly in the UwU language.

```bash
# Run with:
./glados stdlib/test_stdlib_complete.uwu
```

### 6. Memory Leak Tests

**File:** `stdlib/test_memory_leaks.uwu`

UwU programs designed to trigger specific memory leak scenarios:

- `test_single_leak()`: One unfreed allocation
- `test_multiple_leaks()`: Multiple unfreed allocations
- `test_partial_free()`: Some allocations freed
- `test_no_leaks()`: All memory properly freed
- `test_large_leak()`: Large allocation leak
- `test_loop_leak()`: Leaks in loops
- `test_interleaved()`: Interleaved alloc/free pattern
- `test_reverse_free()`: Reverse order free pattern

```bash
# Run with UwUgrind:
./glados --uwugrind stdlib/test_memory_leaks.uwu
```

### 7. UwUgrind Tests

**File:** `stdlib/test_uwugrind.uwu`

Tests for UwUgrind profiler functionality:

- Basic tracking
- Multiple allocations
- Peak memory tracking
- Read/write tracking
- Leak detection
- Complex workflows
- Report format verification

```bash
# Run with UwUgrind:
./glados --uwugrind stdlib/test_uwugrind.uwu
```

### 8. Memory Error Tests

**File:** `stdlib/test_memory_errors.uwu`

Tests for error message verification:

- Double free errors
- Use after free errors
- Out of bounds read/write
- Negative offset errors
- Zero/negative size allocation
- Invalid pointer errors
- Error format reference

```bash
# Run with:
./glados stdlib/test_memory_errors.uwu
```

## Running Tests

### Haskell Unit Tests

```bash
# Run all tests
stack test

# Run specific test suite
stack test --test-arguments="--match StdlibSpec"
stack test --test-arguments="--match MemoryLeakSpec"
stack test --test-arguments="--match UwUgrindIntegrationSpec"
stack test --test-arguments="--match MemoryErrorMessagesSpec"
```

### UwU Test Files

```bash
# Build GLaDOS
make

# Run stdlib tests
./glados stdlib/test_stdlib_complete.uwu

# Run memory leak tests with UwUgrind
./glados --uwugrind stdlib/test_memory_leaks.uwu

# Run UwUgrind tests
./glados --uwugrind stdlib/test_uwugrind.uwu

# Run error message tests
./glados stdlib/test_memory_errors.uwu
```

## Expected Output

### Successful Stdlib Test Output

```
========================================
    UwU Standard Library Test Suite    
========================================

===== Testing: Math Module =====
[TEST] abs(5) = 5: PASS ✓
[TEST] abs(-5) = 5: PASS ✓
...

===== Testing: Memory Module =====
[TEST] calloc(5) created: PASS ✓
[TEST] Memory freed properly: PASS ✓
...

========================================
    All stdlib tests completed!        
========================================
```

### UwUgrind Leak Report

```
==UwUgrind== Memory Check Report
==UwUgrind==
==UwUgrind== HEAP SUMMARY:
==UwUgrind==     total heap usage: 1 allocs, 0 frees, 100 bytes allocated
==UwUgrind==     peak memory usage: 100 bytes
==UwUgrind==
==UwUgrind== LEAK SUMMARY:
==UwUgrind==     definitely lost: 1 blocks, 100 bytes
```

## Test Coverage Summary

| Module | Unit Tests | Integration Tests | UwU Tests |
|--------|------------|-------------------|-----------|
| Math | ✓ | - | ✓ |
| String | ✓ | - | ✓ |
| List | ✓ | - | ✓ |
| Memory | ✓ | ✓ | ✓ |
| Algorithm | ✓ | - | ✓ |
| I/O | ✓ | - | ✓ |
| UwUgrind | ✓ | ✓ | ✓ |
| Error Messages | ✓ | - | ✓ |
| Memory Leaks | ✓ | ✓ | ✓ |
