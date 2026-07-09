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

# Updated expected outputs to include section markers
EXPECTED_INT=$'===Testing Int===list size 3\n1\n2\n3\n--| setitem & setval |--\n3\n12\n13'
EXPECTED_FLOAT=$'===Testing Float===list size 5\n1.000000\n23.000000\n3.145000\n0.000000\n123.000000\n--| setitem & setval |--\n32.000000\n69.000000\n42.000000\n0.000000\n123.000000'
EXPECTED_CHAR=$'===Testing Char===list size 5\nV\nE\nZ\nL\nO\n--| setitem & setval |--\nH\nE\nL\nL\nO'

# ====== BUILD PROCESS ======
function build()
{
    echo -e "${YELLOW}[INFO] Running gcc to compile the project...${RESET}"
    cd $PROJECT_DIR
    gcc tests/ex06.c tests/test_utils.c int.c char.c float.c list.c new.c -o test -Wall -Wextra -std=gnu17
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

    # Parse sections of the output
    int_section=$(echo "$output" | sed -n '/===Testing Int===/,/===Testing Float===/p' | sed '$d')
    float_section=$(echo "$output" | sed -n '/===Testing Float===/,/===Testing Char===/p' | sed '$d')
    char_section=$(echo "$output" | sed -n '/===Testing Char===/,$p')

    # Compare with expected values
    # not crashed so ++ for null values
    ((TESTS_PASSED++))
    if [ "$int_section" == "$EXPECTED_INT" ]; then
        echo -e "${GREEN}[INFO] Int test passed.${RESET}"
        ((TESTS_PASSED++))
    else
        echo -e "${RED}[ERROR] Int test failed.${RESET}"
        echo "Expected:"
        echo "$EXPECTED_INT"
        echo "Got:"
        echo "$int_section"
    fi

    if [ "$float_section" == "$EXPECTED_FLOAT" ]; then
        echo -e "${GREEN}[INFO] Float test passed.${RESET}"
        ((TESTS_PASSED++))
    else
        echo -e "${RED}[ERROR] Float test failed.${RESET}"
        echo "Expected:"
        echo "$EXPECTED_FLOAT"
        echo "Got:"
        echo "$float_section"
    fi

    if [ "$char_section" == "$EXPECTED_CHAR" ]; then
        echo -e "${GREEN}[INFO] Char test passed.${RESET}"
        ((TESTS_PASSED++))
    else
        echo -e "${RED}[ERROR] Char test failed.${RESET}"
        echo "Expected:"
        echo "$EXPECTED_CHAR"
        echo "Got:"
        echo "$char_section"
    fi
}

function run()
{
    if [ -f "./test" ]; then
        echo -e "${YELLOW}[INFO] Running tests...${RESET}"
        output=$(./test)
        check_output "$output"
    else
        echo -e "${RED}[ERROR] Binary not found.${RESET}"
        exit 1
    fi
}

# ====== MAIN SCRIPT ======

echo -e "${YELLOW}[INFO] Starting script.${RESET}"

build
run
rm test

echo -e "${YELLOW}[INFO] Script finished with $TESTS_PASSED/4 tests passed.${RESET}"
