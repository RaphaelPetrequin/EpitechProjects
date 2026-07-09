#!/usr/bin/env bash

SCM_EXAMPLES_DIR="scm_example"
LISP_SHEBANG="#!/usr/bin/sbcl --script"

CHEZ_SCHEME_NAME="chez-scheme"
GLADOS_PATH="glados"

if [ -f "glados" ]; then
    GLADOS_PATH="glados"
elif [ -f "../glados" ]; then
    GLADOS_PATH="../glados"
fi

TEST_FOLDER="$1"

print() {
    COLOR="$1"
    MESSAGE="$2"
    case "$COLOR" in
        "red") COLOR_CODE="\033[0;31m" ;;
        "green") COLOR_CODE="\033[0;32m" ;;
        "yellow") COLOR_CODE="\033[0;33m" ;;
        *) COLOR_CODE="\033[0m" ;;
    esac
    echo -e "${COLOR_CODE}${MESSAGE}\033[0m"
}

PWD=$(pwd)

verify_installed() {
    NEW_NAME="$1"
    if ! command "$CHEZ_SCHEME_NAME" --version &> /dev/null; then
        if "$NEW_NAME" == ""; then
            echo "$CHEZ_SCHEME_NAME is not installed, and no alternative name provided."
            exit 1
        fi
        CHEZ_SCHEME_NAME="$NEW_NAME"
    fi
}

verify_installed "scheme"
verify_installed "chez"
verify_installed "petite"
verify_installed ""

echo "Using Chez Scheme executable: $CHEZ_SCHEME_NAME"

PASSED_COUNTER=0
FAILED_COUNTER=0

test_file() {
    FILE_PATH="$1"
    
    "$CHEZ_SCHEME_NAME" -q < "$FILE_PATH" > "${FILE_PATH%.scm}.out" 2> /tmp/chez_output.log
    "./$GLADOS_PATH" < "$FILE_PATH" > "${FILE_PATH%.scm}.glados.out" 2>/tmp/glados_output.log
    diff -u "${FILE_PATH%.scm}.out" "${FILE_PATH%.scm}.glados.out" > /dev/null
    if [ $? -ne 0 ]; then
        echo -n "Testing file: "
        print "yellow" "$FILE_PATH"
        print "red" "Test failed for $FILE_PATH expected:"
        cat "${FILE_PATH%.scm}.out"
        print "yellow" "with stderr:"
        cat /tmp/chez_output.log
        print "red" "but got:"
        cat "${FILE_PATH%.scm}.glados.out"
        print "yellow" "with stderr:"
        cat /tmp/glados_output.log
        echo "----------------------------------------"
        echo ""
        FAILED_COUNTER=$((FAILED_COUNTER + 1))
    else
        PASSED_COUNTER=$((PASSED_COUNTER + 1))
    fi
}


if [ -n "$TEST_FOLDER" ]; then
    while read -r file; do
        test_file "$file"
    done < <(find "$TEST_FOLDER" -type f -name "*.scm" | sort)
else
    print "yellow" "No specific test folder provided, running all tests in $SCM_EXAMPLES_DIR"
    while read -r file; do
        test_file "$file"
    done < <(find "$SCM_EXAMPLES_DIR" -type f -name "*.scm" | sort)
fi


if [ $FAILED_COUNTER -eq 0 ]; then
    print "green" "All tests passed! Total: $PASSED_COUNTER"
else
    print "red" "$FAILED_COUNTER tests failed. Passed: $PASSED_COUNTER, Failed: $FAILED_COUNTER"
fi
