#!/bin/bash

# ============================
#       VARIABLES             |
# ============================
RED='\033[1;31m'
GREEN='\033[1;32m'
RESET='\033[0m'
YELLOW='\033[1;33m'
BLUE='\033[1;34m'

PATH_BAD_CIRCUITS="./circuits/very_bad_circuicui"
PATH_NTS_SINGLE="./circuits/nts_single"

# You only have to add a path to a wrong file circuit to be tested
TESTS_INPUTS=(
    "${PATH_BAD_CIRCUITS}/no_chipsets.nts"
    "${PATH_BAD_CIRCUITS}/invalid_format1.nts"
    "${PATH_BAD_CIRCUITS}/invalid_format2.nts"
    "${PATH_BAD_CIRCUITS}/invalid_format3.nts"
    "${PATH_BAD_CIRCUITS}/invalid_format4.nts"
    "${PATH_BAD_CIRCUITS}/invalid_format5.nts"
    "${PATH_BAD_CIRCUITS}/invalid_format6.nts"
    "${PATH_BAD_CIRCUITS}/invalid_format7.nts"
    "${PATH_BAD_CIRCUITS}/invalid_format8.nts"
)

# You only have to add a path to a nts_single|command_to_make|expected_output to be tested
TESTS_NTS_SINGLE=(
    "${PATH_NTS_SINGLE}/or.nts|${PATH_NTS_SINGLE}/commands/or.txt|${PATH_NTS_SINGLE}/output/or.txt"
    "${PATH_NTS_SINGLE}/and.nts|${PATH_NTS_SINGLE}/commands/and.txt|${PATH_NTS_SINGLE}/output/and.txt"
    "${PATH_NTS_SINGLE}/false.nts|${PATH_NTS_SINGLE}/commands/false.txt|${PATH_NTS_SINGLE}/output/false.txt"
    "${PATH_NTS_SINGLE}/true.nts|${PATH_NTS_SINGLE}/commands/true.txt|${PATH_NTS_SINGLE}/output/true.txt"
    "${PATH_NTS_SINGLE}/clock.nts|${PATH_NTS_SINGLE}/commands/clock.txt|${PATH_NTS_SINGLE}/output/clock.txt"
)

INPUT_TESTS_PASSED=0
NTS_SINGLE_TESTS_PASSED=0

TOTAL_INPUT_TESTS=${#TESTS_INPUTS[@]}
TOTAL_NTS_SINGLE_TESTS=${#TESTS_NTS_SINGLE[@]}

TOTAL_TESTS=$((TOTAL_INPUT_TESTS + TOTAL_NTS_SINGLE_TESTS))

# ============================
#       MAIN FUNCTIONS        |
# ============================
function test_wrong_input()
{
    ./nanotekspice "$1" > /dev/null 2>&1
    if [ $? -eq 84 ]; then
        ((INPUT_TESTS_PASSED++))
    else
        echo -e "${RED}[ERROR] $1 failed${RESET}"
    fi
}

function check_output()
{
    output="$1"
    expected="$2"
    if [ "$output" != "$(cat $expected)" ]; then
        echo -e "${RED}[ERROR] Output does not match expected result for $2.${RESET}"
    fi
}

function test_subject_sample()
{
    nts_commands="$1"
    nts_file="$2"
    nts_output="$3"
    output=$(cat "$nts_commands" | ./nanotekspice "$nts_file")

    if [ $? -eq 0 ]; then
        check_output "$output" "$nts_output"
        ((NTS_SINGLE_TESTS_PASSED++))
    else
        echo -e "${RED}[ERROR] $nts_files failed${RESET}"
    fi
}

function run()
{
    echo -e "${YELLOW}[INFO] Running tests...${RESET}"

    echo -e "${BLUE}[INFO] Test input...${RESET}"
    for test_case in "${TESTS_INPUTS[@]}"; do
        test_wrong_input "$test_case"
    done

    echo -e "${BLUE}[INFO] Test subject sample...${RESET}"
    for test_case in "${TESTS_NTS_SINGLE[@]}"; do
        IFS='|' read -r nts_file nts_commands nts_output <<< "$test_case"
        test_subject_sample "$nts_commands" "$nts_file" "$nts_output"
    done
}

# ============================
#       STARTING SCRIPT       |
# ============================
echo -e "${YELLOW}[INFO] Starting script.${RESET}"

run

TOTAL_TESTS_PASSED=$((INPUT_TESTS_PASSED + NTS_SINGLE_TESTS_PASSED))

echo -e "${YELLOW}[INFO] Script finished:${RESET}"
echo -e "${BLUE}[INFO] Test input finished with $INPUT_TESTS_PASSED/$TOTAL_INPUT_TESTS tests passed.${RESET}"
echo -e "${BLUE}[INFO] Test subject sample finished with $NTS_SINGLE_TESTS_PASSED/$TOTAL_NTS_SINGLE_TESTS tests passed.${RESET}"
echo -e "${YELLOW}[INFO] $TOTAL_TESTS_PASSED/$TOTAL_TESTS tests passed in total.${RESET}"

# ============================
#       EOF                   |
# ============================





# # ====== MAIN FUNCTIONS ======

# # function check_output ()
# # {
# #     if [ $? -eq $1 ] && [ "$output" == "$2" ]; then
# #         echo -e "${GREEN}[INFO] $3 successed${RESET}"
# #         ((TOTAL_TESTS_PASSED++))
# #     else
# #         echo -e "${RED}[ERROR] $3 failed with exit code $?.${RESET}"
# #     fi
# # }

# # function test_ok ()
# # {
# #     output=$(echo "sa pb pb pb sa pa pa pa" | ./pushswap_checker 2 1 3 6 5 8)
# #     check_output 0 "OK" "test_ok 1"

# #     output=$(echo "" | ./pushswap_checker 1 2 3 4 5)
# #     check_output 0 "OK" "test_ok 2"

# #     output=$(echo "sa sb sc pa pb ra rb rr rra rrb rrr pa" | ./pushswap_checker 1 2 3 4 5 6)
# #     check_output 0 "OK" "test_ok 3"

# #     output=$(echo "sa sb sc pa pb ra rb rr rra rrb rrr pa" | ./pushswap_checker)
# #     check_output 0 "OK" "test_ok 4"
# # }

# # function test_ko ()
# # {
# #     output=$(echo "sa pb pb pb" | ./pushswap_checker 2 1 3 6 5 8)
# #     check_output 0 "KO: ([6,5,8],[3,2,1])" "test_ko 1"

# #     output=$(echo "sa sb sc pa pb ra rb rr rra rrb rrr" | ./pushswap_checker 1 2 3 4 5 6)
# #     check_output 0 "KO: ([2,3,4,5,6],[1])" "test_ko 2"
# # }

# function test_84()
# {
#     echo "exit" | ./nanotekspice "$1"
#     if [ $? -eq 84 ]; then
#         echo -e "${GREEN}[INFO] $1 successed${RESET}"
#         ((TOTAL_TESTS_PASSED++))
#     else
#         echo -e "${RED}[ERROR] $1 failed${RESET}"
#     fi
# }

# function run()
# {
#     echo -e "${YELLOW}[INFO] Running tests...${RESET}"
#     for test_case in "${TESTS_INPUTS[@]}"; do
#         echo "$test_case"
#         test_84 "$test_case"
#     done


#     # test_ok
#     # test_ko
# }

# echo -e "${YELLOW}[INFO] Starting script.${RESET}"

# run

# echo -e "${YELLOW}[INFO] Script finished with $TOTAL_TESTS_PASSED/8 tests passed.${RESET}"