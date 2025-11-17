#!/bin/bash
# Test invalid timeout values

echo "=== Test: Invalid Timeout Value ==="

./mytimeout abc echo hi
RET=$?
echo "Exit code (abc): $RET"

./mytimeout -1 echo hi
RET2=$?
echo "Exit code (-1): $RET2"

if [ "$RET" -eq 2 ] && [ "$RET2" -eq 2 ]; then
    echo "PASS: Invalid values rejected"
else
    echo "FAIL: Expected exit code 2 for invalid input"
fi
