#!/bin/bash

# ============================
#       VARIABLES             |
# ============================
RED='\033[1;31m'
GREEN='\033[1;32m'
RESET='\033[0m'
YELLOW='\033[1;33m'
BLUE='\033[1;34m'

TESTS_INPUTS=(
    "lib/arcade_caca.so",
    "lib/arcade_caca",
    "lib/arcade_flappy.so",
    "",
)

INPUT_TESTS_PASSED=0
TOTAL_TESTS=${#TESTS_INPUTS[@]}

# ============================
#       MAIN FUNCTIONS        |
# ============================
function test_wrong_input()
{
    ./arcade "$1" > /dev/null 2>&1
    if [ $? -eq 84 ]; then
        ((INPUT_TESTS_PASSED++))
    else
        echo -e "${RED}[ERROR] $1 failed${RESET}"
    fi
}

function run()
{
    for test_case in "${TESTS_INPUTS[@]}"; do
        test_wrong_input "$test_case"
    done
}

# ============================
#       STARTING SCRIPT       |
# ============================
echo -e "${YELLOW}[INFO] Starting script.${RESET}"

run

TOTAL_TESTS_PASSED=$((INPUT_TESTS_PASSED))

echo -e "${YELLOW}[INFO] Script finished.${RESET}"
echo -e "${YELLOW}[INFO] $TOTAL_TESTS_PASSED/$TOTAL_TESTS tests passed in total.${RESET}"

# ============================
#       EOF                   |
# ============================
