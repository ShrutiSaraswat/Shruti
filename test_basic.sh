#!/bin/bash
# Test basic timeout behavior of mytimeout

echo "=== Test: Basic Timeout ==="
./mytimeout 2 sleep 10
RET=$?
echo "Exit code: $RET"

if [ "$RET" -eq 124 ]; then
    echo "PASS: Process timed out correctly"
else
    echo "FAIL: Expected exit code 124"
fi
