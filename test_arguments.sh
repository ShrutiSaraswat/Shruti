#!/bin/bash
# Test passing arguments properly through mytimeout

echo "=== Test: Argument Passing ==="
./mytimeout 3 bash -c "echo first; sleep 5; echo second"
RET=$?
echo "Exit code: $RET"

if [ "$RET" -eq 124 ]; then
    echo "PASS: Timeout killed command mid-way"
else
    echo "FAIL: Expected exit code 124"
fi
