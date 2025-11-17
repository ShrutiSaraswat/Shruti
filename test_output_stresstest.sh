#!/bin/bash
# Stress test: command prints a lot of output

echo "=== Test: Output Stress Test ==="
./mytimeout 2 bash -c "yes hi"
RET=$?
echo "Exit code: $RET"

if [ "$RET" -eq 124 ]; then
    echo "PASS: Timeout triggered correctly during high output"
else
    echo "FAIL: Expected exit code 124"
fi
