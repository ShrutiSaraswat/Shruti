#!/bin/bash
# Runs all test scripts in order

chmod +x test_*.sh
chmod +x spawn.sh

echo "========== Running All Tests =========="

for t in test_*.sh; do
    echo
    echo "--- Running $t ---"
    bash "$t"
done

echo "======================================="
echo "All tests executed."
