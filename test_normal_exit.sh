#!/bin/bash
# Test command that finishes before timeout

echo "=== Test: Normal Exit ==="
./mytimeout 5 bash -c "sleep 1"
RET=$?
echo "Exit code: $RET"

if [ "$RET" -eq 0 ]; then
    echo "PASS: Normal exit detected"
else
    echo "FAIL: Expected exit code 0"
fi
