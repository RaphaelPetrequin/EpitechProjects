#!/usr/bin/env bash
##
## EPITECH PROJECT, 2025
## B-PDG-300-STG-3-1-PDGRUSH2-leo.quinzler
## File description:
## ex06_tests.sh
##

# ===== VARIABLES =====
RED='\033[1;31m'
GREEN='\033[1;32m'
RESET='\033[0m'
YELLOW='\033[1;33m'

SCRIPT_DIR="$(dirname "$(realpath "$0")")"
PROJECT_DIR="$SCRIPT_DIR/.."
TESTS_PASSED=0

TEST_FILES=("tests/test_list_get.c" "tests/test_list_set.c")

# ====== BUILD PROCESS ======
function build()
{
    echo -e "${YELLOW}[INFO] Compiling $BINARY_NAME...${RESET}"
    cd $PROJECT_DIR
    gcc "$BINARY_NAME" int.c char.c float.c list.c new.c tests/test_utils.c -o test -Wall -Wextra -std=gnu17
    if [ $? -ne 0 ]; then
        echo -e "${RED}[ERROR] Compilation failed.${RESET}"
        exit 1
    fi
    echo -e "${GREEN}[INFO] Build successful.${RESET}"
}

# ====== FUNCTIONS ======

function check_output()
{
    local output="$1"
    local exit_code="$2"

    if [[ $exit_code -eq 134 && "$output" == *"Index out of range"* ]]; then
        echo -e "${GREEN}[PASS] Test passed: Correct return code and error message.${RESET}"
        ((TESTS_PASSED++))
    else
        echo -e "${RED}[FAIL] Test failed.${RESET}"
        if [[ $exit_code -ne 134 ]]; then
            echo -e "${YELLOW}[INFO] Expected return code 134 but got $exit_code.${RESET}"
        fi
        if [[ "$output" != *"Index out of range"* ]]; then
            echo -e "${YELLOW}[INFO] Expected error message 'Index out of range' not found in output.${RESET}"
        fi
        rm -f test
        exit 1
    fi
}

function run()
{
    if [ -f "./test" ]; then
        echo -e "${YELLOW}[INFO] Running tests...${RESET}"
        output=$(./test 2>&1)
        exit_code=$?
        check_output "$output" "$exit_code"
    else
        echo -e "${RED}[ERROR] Binary not found.${RESET}"
        exit 1
    fi
}

# ====== MAIN SCRIPT ======

echo -e "${YELLOW}[INFO] Starting script.${RESET}"

for TEST_FILE in "${TEST_FILES[@]}"; do

    BINARY_NAME="$TEST_FILE"

    echo -e "${YELLOW}[INFO] Testing with $BINARY_NAME...${RESET}"
    build
    run
    rm -f test
done

echo -e "${YELLOW}[INFO] Script finished with $TESTS_PASSED/${#TEST_FILES[@]} tests passed.${RESET}"
