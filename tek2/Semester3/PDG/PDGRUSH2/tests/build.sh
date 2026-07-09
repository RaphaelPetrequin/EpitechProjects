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

TESTS_PASSED=0

# ===== FUNCTIONS =====

function run_script()
{
    local script_name="$1"

    echo -e "${YELLOW}[INFO] Running $script_name...${RESET}"
    bash "$script_name"
    if [ $? -ne 0 ]; then
        echo -e "${RED}[ERROR] $script_name failed. Exiting.${RESET}"
        exit 1
    else
        echo -e "${GREEN}[INFO] $script_name succeeded.${RESET}"
        ((TESTS_PASSED += $2))
    fi
}

# ===== MAIN SCRIPT =====

echo -e "${YELLOW}[INFO] Starting build process.${RESET}"

run_script "tests/ex06_tests.sh" 4
run_script "tests/ex06_raise.sh" 2

echo -e "${GREEN}[INFO] All scripts executed successfully.${RESET}"
echo -e "${GREEN}[INFO] Script finished with $TESTS_PASSED/6 tests passed.${RESET}"
exit 0

