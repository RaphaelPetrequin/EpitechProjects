#!/bin/bash

# Test script for GLaDOS interpreter
# Runs ./glados on all .uwu files and compares exit codes and outputs

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
GLADOS_BIN="${SCRIPT_DIR}/glados"
RESULTS_FILE="${SCRIPT_DIR}/test_results.txt"
DETAILED_RESULTS_FILE="${SCRIPT_DIR}/test_results_detailed.txt"

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
CYAN='\033[0;36m'
NC='\033[0m' # No Color

# Check if glados binary exists
if [ ! -f "$GLADOS_BIN" ]; then
    echo -e "${RED}Error: glados binary not found at $GLADOS_BIN${NC}"
    exit 1
fi

# Clear previous results
> "$RESULTS_FILE"
> "$DETAILED_RESULTS_FILE"

echo -e "${BLUE}=== GLaDOS Test Suite ===${NC}"
echo "Testing all .uwu files in the workspace..."
echo ""

total_tests=0
passed_tests=0
failed_tests=0
declare -A test_categories

# Function to run a test
run_test() {
    local file="$1"
    local args="$2"
    local description="$3"
    local filename=$(basename "$file")
    local dir=$(dirname "$file")
    local relative_path="${file#$SCRIPT_DIR/}"
    local category=$(echo "$relative_path" | cut -d'/' -f1)
    
    total_tests=$((total_tests + 1))
    
    # Run glados and capture output and exit code
    if [ -z "$args" ]; then
        output=$("$GLADOS_BIN" "$file" 2>&1)
    else
        # Don't quote args - pass them as-is for proper argument splitting
        output=$("$GLADOS_BIN" "$file" $args 2>&1)
    fi
    exit_code=$?
    
    # Build test label
    local test_label="$relative_path"
    [ -n "$description" ] && test_label="$test_label ($description)"
    
    echo -e "${YELLOW}Test $total_tests: $test_label${NC}"
    echo "Exit Code: $exit_code"
    
    # Log to detailed results file
    {
        echo "=== $test_label ==="
        if [ -n "$args" ]; then
            echo "Arguments: $args" | head -c 200
            if [ ${#args} -gt 200 ]; then
                echo "... (truncated)"
            else
                echo ""
            fi
        fi
        echo "Exit Code: $exit_code"
        echo "Output:"
        echo "$output"
        echo ""
    } >> "$DETAILED_RESULTS_FILE"
    
    # Log to summary results file
    {
        echo "$test_label: Exit Code $exit_code"
    } >> "$RESULTS_FILE"
    
    if [ $exit_code -eq 0 ]; then
        echo -e "${GREEN}✓ PASS${NC}"
        passed_tests=$((passed_tests + 1))
    else
        echo -e "${RED}✗ FAIL${NC}"
        failed_tests=$((failed_tests + 1))
    fi
    
    echo "Output:"
    output_lines=$(echo "$output" | wc -l)
    if [ $output_lines -gt 15 ]; then
        echo "$output" | head -15
        echo "... (truncated, $output_lines lines total)"
    else
        echo "$output"
    fi
    echo ""
}

# Find and test all .uwu files
echo -e "${CYAN}--- Basic Tests (all .uwu files) ---${NC}"
while IFS= read -r file; do
    run_test "$file"
done < <(find "$SCRIPT_DIR" -name "*.uwu" -type f -not -path "*/\.*" | sort)

# Run additional targeted tests
echo -e "${CYAN}--- Standard Library Tests ---${NC}"
if [ -f "$SCRIPT_DIR/stdlib/test_stdlib.uwu" ]; then
    run_test "$SCRIPT_DIR/stdlib/test_stdlib.uwu" "" "stdlib comprehensive"
fi

# Test argc with arguments
echo -e "${CYAN}--- Argc Tests with Arguments ---${NC}"
if [ -f "$SCRIPT_DIR/argc/argc.uwu" ]; then
    run_test "$SCRIPT_DIR/argc/argc.uwu" "hello world test" "argc with 3 args"
    run_test "$SCRIPT_DIR/argc/argc.uwu" "single" "argc with 1 arg"
    run_test "$SCRIPT_DIR/argc/argc.uwu" "arg1 arg2 arg3 arg4" "argc with 4 args"
fi

# Test bsq with map data
echo -e "${CYAN}--- BSQ Tests with Maps ---${NC}"
if [ -f "$SCRIPT_DIR/bsq/bsq.uwu" ] && [ -d "$SCRIPT_DIR/bsq/maps" ]; then
    # Test with empty map
    if [ -f "$SCRIPT_DIR/bsq/maps/97_21_empty" ]; then
        run_test "$SCRIPT_DIR/bsq/bsq.uwu" "$(cat $SCRIPT_DIR/bsq/maps/97_21_empty)" "bsq empty 97x21"
    fi
    
    # Test with filled map
    if [ -f "$SCRIPT_DIR/bsq/maps/34_137_filled" ]; then
        run_test "$SCRIPT_DIR/bsq/bsq.uwu" "$(cat $SCRIPT_DIR/bsq/maps/34_137_filled)" "bsq filled 34x137"
    fi
    
    # Test with obstacles
    if [ -f "$SCRIPT_DIR/bsq/maps/100_100" ]; then
        run_test "$SCRIPT_DIR/bsq/bsq.uwu" "$(cat $SCRIPT_DIR/bsq/maps/100_100)" "bsq obstacles 100x100"
    fi
fi

# Print summary
echo -e "${BLUE}=== Test Summary ===${NC}"
echo "Total Tests: $total_tests"
echo -e "Passed: ${GREEN}$passed_tests${NC}"
echo -e "Failed: ${RED}$failed_tests${NC}"
echo ""
echo -e "Summary results saved to: ${CYAN}$RESULTS_FILE${NC}"
echo -e "Detailed results saved to: ${CYAN}$DETAILED_RESULTS_FILE${NC}"

# Print pass rate
if [ $total_tests -gt 0 ]; then
    pass_rate=$((passed_tests * 100 / total_tests))
    echo -e "Pass Rate: ${CYAN}${pass_rate}%${NC}"
fi

echo ""

# Exit with appropriate code
if [ $failed_tests -eq 0 ]; then
    echo -e "${GREEN}All tests passed!${NC}"
    exit 0
else
    echo -e "${RED}Some tests failed. Check detailed results for more information.${NC}"
    exit 1
fi
