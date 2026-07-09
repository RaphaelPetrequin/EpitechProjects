# GLaDOS Testing Commands

Quick reference for running all test suites. Copy-paste ready!

---

## Prerequisites

```bash
# Build GLaDOS first
cd /home/depop/delivery/semester_tek3/GLaDOS
make
```

---

## Haskell Unit Tests (HSpec)

### Run ALL Tests
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && stack test
```

### Run Specific Test Suites

**Stdlib Tests:**
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && stack test --test-arguments="--match StdlibSpec"
```

**Memory Leak Tests:**
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && stack test --test-arguments="--match MemoryLeakSpec"
```

**UwUgrind Integration Tests:**
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && stack test --test-arguments="--match UwUgrindIntegrationSpec"
```

**Memory Error Messages Tests:**
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && stack test --test-arguments="--match MemoryErrorMessagesSpec"
```

### Run Specific Sub-Tests

**Math Module Only:**
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && stack test --test-arguments="--match 'StdlibSpec/Math Module'"
```

**String Module Only:**
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && stack test --test-arguments="--match 'StdlibSpec/String Module'"
```

**List Module Only:**
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && stack test --test-arguments="--match 'StdlibSpec/List Module'"
```

**Memory Module Only:**
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && stack test --test-arguments="--match 'StdlibSpec/Memory Module'"
```

**Algorithm Module Only:**
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && stack test --test-arguments="--match 'StdlibSpec/Algorithm Module'"
```

**I/O Module Only:**
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && stack test --test-arguments="--match 'StdlibSpec/I/O Module'"
```

---

## UwU Language Tests

### Simple Test (all core features)
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && ./glados stdlib/test_simple.uwu
```

### Memory Leak Tests (with UwUgrind)
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && ./glados uwugrind stdlib/test_memory_leaks.uwu
```

### UwUgrind Profiler Tests
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && ./glados uwugrind stdlib/test_uwugrind.uwu
```

### Memory Error Tests
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && ./glados stdlib/test_memory_errors.uwu
```

### UwUgrind Verbose Mode
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && ./glados uwugrind -v stdlib/test_memory_leaks.uwu
```

### UwUgrind Show Events
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && ./glados uwugrind -e stdlib/test_uwugrind.uwu
```

---

## Quick Test Commands

### One-liner: Run Everything
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && stack test && ./glados stdlib/test_simple.uwu && ./glados uwugrind stdlib/test_memory_leaks.uwu
```

### Build + Test
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && make && stack test
```

### Verbose Output
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && stack test --test-arguments="--format=progress"
```

### With Color Output
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && stack test --test-arguments="--color=always"
```

---

## Debugging Failed Tests

### Rerun Failed Tests Only
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && stack test --test-arguments="--rerun"
```

### Run with Specific Seed (reproducible)
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && stack test --test-arguments="--seed=12345"
```

### Show First Failure Only
```bash
cd /home/depop/delivery/semester_tek3/GLaDOS && stack test --test-arguments="--fail-fast"
```

---

## Test Files Location

| Type | Location |
|------|----------|
| HSpec Tests | `/home/depop/delivery/semester_tek3/GLaDOS/test/` |
| UwU Tests | `/home/depop/delivery/semester_tek3/GLaDOS/stdlib/` |
| Copies in GLaDOS.Uwu | `/home/depop/delivery/semester_tek3/GLaDOS.Uwu/tests/` |

---

## Expected Results

**HSpec Tests:** `1244 examples, 0 failures`

**UwU Stdlib Test:** All tests show `PASS ✓`

**UwUgrind Leak Test:** Shows memory report with leak summary
