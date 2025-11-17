#!/bin/bash
# Tests whether mytimeout kills subprocesses (process group)

echo "=== Test: Subprocess Group Kill ==="

chmod +x spawn.sh
./mytimeout 2 ./spawn.sh
RET=$?

echo "Exit code: $RET"
echo "Checking for leftover sleep processes..."

if pgrep sleep > /dev/null; then
    echo "FAIL: Subprocess survived!"
    pgrep sleep
else
    echo "PASS: All subprocesses terminated"
fi
