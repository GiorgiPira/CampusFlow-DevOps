#!/usr/bin/env bash
set -euo pipefail

BASE_URL="http://127.0.0.1:8000"

passed=0
failed=0

#temporary file
body=$(mktemp)
trap 'rm -f "$body"' EXIT

#checking the HTTP status
check_response(){
    local name="$1"
    local expected_status="$2"
    local expected_output="$3"
    local path="$4"
    local status

    if status=$(curl -sS --max-time 40 \
        -o "$body" -w "%{http_code}" "$BASE_URL$path") &&
        [ "$status" = "$expected_status" ] &&
        grep -Fq -- "$expected_output" "$body"; then

        echo "PASS: $name"
        passed=$((passed + 1))
    else
        echo "FAIL: $name"
        echo "HTTP status: $status"
        cat "$body"
        failed=$((failed + 1))
    fi
}

echo "CampusFlow website tests"

#checks if the website is accessible
check_response "Homepage" \
    200 "CampusFlow" "/"

check_response "HTML form" \
    200 'id="event-form"' "/index.html"

#checks financial calculations
check_response "Profitable event" \
    200 "Expected profit: EUR 260.00" \
    "/calculate?attendees=80&ticket=10&sponsor=200&fixed=300&food=5&noshow=10"

check_response "Unprofitable event" \
    200 "Event status: UNPROFITABLE" \
    "/calculate?attendees=80&ticket=2&sponsor=0&fixed=300&food=5&noshow=10"

check_response "Zero attendance" \
    200 "Expected attendance: 0" \
    "/calculate?attendees=80&ticket=10&sponsor=200&fixed=300&food=5&noshow=100"

#checks invalid parameters
check_response "Negative ticket price" \
    400 "Missing or invalid event parameters" \
    "/calculate?attendees=80&ticket=-10&sponsor=200&fixed=300&food=5&noshow=10"

check_response "Invalid no-show rate" \
    400 "Missing or invalid event parameters" \
    "/calculate?attendees=80&ticket=10&sponsor=200&fixed=300&food=5&noshow=110"

check_response "Fractional attendance" \
    400 "Missing or invalid event parameters" \
    "/calculate?attendees=80.5&ticket=10&sponsor=200&fixed=300&food=5&noshow=10"

check_response "Missing parameters" \
    400 "Missing or invalid event parameters" \
    "/calculate?attendees=80"

check_response "Non-numeric input" \
    400 "Missing or invalid event parameters" \
    "/calculate?attendees=abc&ticket=10&sponsor=200&fixed=300&food=5&noshow=10"

#checks nonexistent pages
check_response "Unknown page" \
    404 "Page not found." "/unknown"

#displaying final results
total=$((passed + failed))

echo ""
echo "Website test results"
echo "Total tests: $total"
echo "Passed: $passed"
echo "Failed: $failed"

if [ "$failed" -gt 0 ]; then
    exit 1
fi

echo "All website tests passed successfully"
exit 0