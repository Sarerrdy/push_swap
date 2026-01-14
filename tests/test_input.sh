#!/bin/bash

# Correct paths based on your project structure
PUSH_SWAP=../push_swap
CHECKER=../checker

GREEN="\033[0;32m"
RED="\033[0;31m"
NC="\033[0m"

print_header() {
    echo -e "\n=============================="
    echo -e "$1"
    echo -e "=============================="
}

run_test() {
    INPUT="$1"
    EXPECT="$2"

    OUTPUT=$($PUSH_SWAP $INPUT 2>&1)
    CHECK=$($PUSH_SWAP $INPUT 2>/dev/null | $CHECKER $INPUT 2>&1)

    if [[ "$EXPECT" == "error" ]]; then
        if [[ "$OUTPUT" == "Error" ]]; then
            echo -e "$GREEN[OK]$NC Error correctly detected for: '$INPUT'"
        else
            echo -e "$RED[FAIL]$NC Expected Error for: '$INPUT'"
            echo "Got: $OUTPUT"
        fi
    else
        if [[ "$CHECK" == "OK" ]]; then
            COUNT=$(echo "$OUTPUT" | wc -l)
            echo -e "$GREEN[OK]$NC Sorted '$INPUT' in $COUNT ops"
        else
            echo -e "$RED[FAIL]$NC Sorting failed for: '$INPUT'"
            echo "Checker output: $CHECK"
        fi
    fi
}

print_header "Testing INVALID inputs"

run_test '""' error
run_test "\" \"" error
run_test "3 a 2" error
run_test "2147483648" error
run_test "-2147483649" error
run_test "1 2 3 2" error
run_test "+--5" error
run_test "5a" error

print_header "Testing SMALL valid inputs"

run_test "2 1"
run_test "3 2 1"
run_test "1 3 2"
run_test "4 3 2 1"
run_test "5 1 4 2 3"

print_header "Testing RANDOM inputs (10 runs each)"

for N in 5 10 50 100; do
    echo -e "\n--- Random size $N ---"
    for i in {1..10}; do
        ARG=$(seq 1 $N | shuf)
        CHECK=$($PUSH_SWAP $ARG | $CHECKER $ARG)
        if [[ "$CHECK" == "OK" ]]; then
            COUNT=$($PUSH_SWAP $ARG | wc -l)
            echo -e "$GREEN[OK]$NC $N numbers sorted in $COUNT ops"
        else
            echo -e "$RED[FAIL]$NC Random test failed for size $N"
            echo "Input: $ARG"
            exit 1
        fi
    done
done

print_header "All tests completed"
