#!/usr/bin/env bash
set -euo pipefail
IMAGE="campusflow:1.0"
passed=0
failed=0

#check the outpu
check_output(){
    local name="$1"
    local expected="$2"
    shift 2

    local output
    if output=$(docker run --rm "$IMAGE" "$@" 2>&1) &&
       grep -Fq -- "$expected" <<< "$output"; then
        echo "PASS: $name"
        passed=$((passed + 1))
    else
        echo "FAIL: $name"
        echo "$output"
        failed=$((failed + 1))
    fi
}

check_invalid(){
    local name="$1"
    shift
    local output
    local status=0
    output=$(docker run --rm "$IMAGE" "$@" 2>&1) || status=$?

    if [ "$status" -eq 1 ] &&
       grep -Fq "Error: expected six valid parameters" <<< "$output"; then
        echo "PASS: $name"
        passed=$((passed + 1))
    else
        echo "FAIL: $name"
        echo "$output"
        failed=$((failed + 1))
    fi
}

echo "Campusflow Bash test"

#financial calculations
check_output "Profitable event" \
    "Expected profit: EUR 260.00" \
    80 10 200 300 5 10

check_output "Unprofitable event" \
    "Event status: UNPROFITABLE" \
    80 2 0 300 5 10

check_output "Break-even event" \
    "Event status: BREAK-EVEN" \
    20 10 200 300 5 0

check_output "Expected attendance" \
    "Expected attendance: 72" \
    80 10 200 300 5 10

check_output "Minimum ticket price" \
    "Minimum ticket price: EUR 6.39" \
    80 10 200 300 5 10

check_output "Profit margin" \
    "Profit margin: 28.26%" \
    80 10 200 300 5 10

#boundary conditions
check_output "Zero attendance" \
    "Expected attendance: 0" \
    80 10 200 300 5 100

check_output "Zero revenue" \
    "Profit margin: N/A" \
    0 0 0 0 0 0

check_output "Impossible break-even" \
    "Break-even attendance: Not possible within capacity" \
    10 10 0 300 5 0

check_output "High financial risk" \
    "Financial risk: HIGH" \
    80 2 0 300 5 10

check_output "Low financial risk" \
    "Financial risk: LOW" \
    80 10 200 300 5 10

check_invalid "Negative ticket price" \
    80 -10 200 300 5 10

check_invalid "Invalid no-show percentage" \
    80 10 200 300 5 110

check_invalid "Non-numeric input" \
    abc 10 200 300 5 10

check_invalid "Missing arguments" \
    80 10 200

#displaying final results
total=$((passed + failed))

echo ""
echo "Test results"
echo "Total tests: $total"
echo "Passed: $passed"
echo "Failed: $failed"

if [ "$failed" -gt 0 ]; then
    exit 1
fi
echo "All Bash tests passed successfully"
exit 0