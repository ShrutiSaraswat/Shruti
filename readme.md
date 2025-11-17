# 📘 `mytimeout` — A Strict Timeout Command in C

`mytimeout` is a lightweight, robust reimplementation of the Unix `timeout` command.
It uses:

- `fork()`
- `execvp()`
- `alarm()`
- `SIGALRM`
- Process groups (`setpgid`)

…to enforce **hard time limits**, killing the child **and all of its subprocesses** when the timer expires.

---

## 🚀 Features

✔ Enforces strict execution time limits
✔ Kills entire child **process groups**
✔ Safe, minimal signal-handling design
✔ Compatible with Linux/macOS/WSL
✔ Mimics GNU `timeout` behavior (exit code 124 on timeout)

---

# 📦 Build Instructions

Save the file as `mytimeout.c`, then compile:

```bash
gcc -o mytimeout mytimeout.c
```

Verify:

```bash
./mytimeout
```

---

# 🧠 Usage

```bash
./mytimeout SECONDS COMMAND [ARG...]
```

Examples:

```bash
./mytimeout 2 sleep 10
./mytimeout 5 echo hello
./mytimeout 10 ./script_that_spawns_children.sh
```

---

# 🧪 Test Suite

Below is a complete set of manual tests to verify functionality.

---

# 🔹 Test 1 — Basic Timeout

**Command:**

```bash
./mytimeout 2 sleep 10
echo $?
```

**Expected:**

- Prints: `Command timed out after 2 seconds`
- Exit code **124**

---

# 🔹 Test 2 — Command Finishes Before Timeout

```bash
./mytimeout 5 bash -c "sleep 1"
echo $?
```

Expected exit code: `0`

---

# 🔹 Test 3 — Child Process Killed by Signal

```bash
./mytimeout 5 bash -c "kill -9 $$"
echo $?
```

Expected exit code: `137` (128 + SIGKILL)

---

# 🔹 Test 4 — Invalid Timeout Value

```bash
./mytimeout abc echo hi
./mytimeout -1 echo hi
```

Expected exit code: `2`

---

# 🔹 Test 5 — Exec Failure

```bash
./mytimeout 2 nonexistentcommand
echo $?
```

Expected exit code: `127`

---

# 🔹 Test 6 — Subprocess (Process Group) Kill

Create script:

```bash
cat << 'EOF' > spawn.sh
#!/bin/bash
sleep 100 &
wait
EOF
chmod +x spawn.sh
```

Run:

```bash
./mytimeout 2 ./spawn.sh
```

Then verify:

```bash
pgrep sleep  # should show nothing
```

---

# 🔹 Test 7 — Output Stress Test

```bash
./mytimeout 2 bash -c "yes hi"
echo $?
```

Expected exit code: `124`

---

# 🔹 Test 8 — Zero/Negative Timeout

```bash
./mytimeout 0 echo hi
./mytimeout -1 echo hi
```

Expected exit code: `2`

---

# 🔹 Test 9 — Alarm Cleanup

```bash
./mytimeout 3 echo done
sleep 5
```

Expected: No stray timeout message.

---

# 🔹 Test 10 — Argument Passing

```bash
./mytimeout 3 bash -c "echo first; sleep 5; echo second"
```

Expected: prints "first", then times out, exit code: `124`

---

# 🔧 Optional Additional Tests

- Large tree of child processes
- Pipelines (`bash -c 'sleep 5 | cat'`)
- Interactive commands (`cat`)
- Docker/CI tests

---

# 🧪 **How to Use All Tests**

Save each test script (`*.sh`) into your project directory.

Make them executable:

```bash
chmod +x *.sh
```

Run the full test suite:

```bash
./run_all_tests.sh
```
