#!/bin/bash
##
## EPITECH PROJECT, 2025
## B-PDG-300-STG-3-1-PDGRUSH1-raphael.petrequin
## File description:
## pushswapCheckerTest.sh
##

# ===== VARIABLES =====
RED='\033[1;31m'
GREEN='\033[1;32m'
RESET='\033[0m'
YELLOW='\033[1;33m'

SCRIPT_DIR="$(dirname "$(realpath "$0")")"
PROJECT_DIR="$SCRIPT_DIR/.."
TESTS_PASSED=0

# ====== BUILD PROCESS ======
function build ()
{
    echo -e "${YELLOW}[INFO] Running 'make' to compile the project...${RESET}"
    cd $PROJECT_DIR
    make
    if [ $? -ne 0 ]; then
        echo -e "${RED}[ERROR] Compilation failed.${RESET}"
        exit 1
    fi
    echo -e "${GREEN}[INFO] ${GREEN}Build successful.${RESET}"
}

# ====== FUNCTIONS ======

function check_output ()
{
    if [ $? -eq $1 ] && [ "$output" == "$2" ]; then
        echo -e "${GREEN}[INFO] $3 successed${RESET}"
        ((TESTS_PASSED++))
    else
        echo -e "${RED}[ERROR] $3 failed with exit code $?.${RESET}"
    fi
}

function test_ok ()
{
    output=$(echo "sa pb pb pb sa pa pa pa" | ./pushswap_checker 2 1 3 6 5 8)
    check_output 0 "OK" "test_ok 1"

    output=$(echo "" | ./pushswap_checker 1 2 3 4 5)
    check_output 0 "OK" "test_ok 2"

    output=$(echo "sa sb sc pa pb ra rb rr rra rrb rrr pa" | ./pushswap_checker 1 2 3 4 5 6)
    check_output 0 "OK" "test_ok 3"

    output=$(echo "sa sb sc pa pb ra rb rr rra rrb rrr pa" | ./pushswap_checker)
    check_output 0 "OK" "test_ok 4"
}

function test_ko ()
{
    output=$(echo "sa pb pb pb" | ./pushswap_checker 2 1 3 6 5 8)
    check_output 0 "KO: ([6,5,8],[3,2,1])" "test_ko 1"

    output=$(echo "sa sb sc pa pb ra rb rr rra rrb rrr" | ./pushswap_checker 1 2 3 4 5 6)
    check_output 0 "KO: ([2,3,4,5,6],[1])" "test_ko 2"
}

function test_84 ()
{
    output=$(echo "bad input" | ./pushswap_checker 2 1 3 6 5 8)
    check_output 84 "" "test_84 1"

    output=$(echo "sa pb pb pb" | ./pushswap_checker b a d i n p u t)
    check_output 84 "" "test_84 2"
}

function run()
{
    if [ -f "./pushswap_checker" ]; then
        echo -e "${YELLOW}[INFO] Running tests...${RESET}"
        test_ok
        test_ko
        test_84
    else
        echo -e "${RED}[ERROR] Binary not found.${RESET}"
        exit 1
    fi
}

echo -e "${YELLOW}[INFO] Starting script.${RESET}"

build
run

echo -e "${YELLOW}[INFO] Script finished with $TESTS_PASSED/8 tests passed.${RESET}"
