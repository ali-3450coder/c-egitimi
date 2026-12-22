#!/usr/bin/env bash
# test_shell.sh — end-to-end integration tests for msh in BATCH mode (commands
# piped on stdin). Covers pipelines, redirection, builtins and exit codes.
# Fails (exit 1) if any check fails, so `make test` / CI goes red. M19.3a Bolum 6.
set -u

MSH="${1:-./msh}"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
pass=0; fail=0

# check <name> <expected> <actual>
check() {
    if [ "$2" = "$3" ]; then
        pass=$((pass + 1))
        printf 'ok   %s\n' "$1"
    else
        fail=$((fail + 1))
        printf 'FAIL %s: expected [%s] got [%s]\n' "$1" "$2" "$3"
    fi
}

# 1) simple command
check "echo" "hello" "$(printf 'echo hello\n' | "$MSH")"

# 2) two-stage pipeline
check "pipe2" "HELLO" "$(printf 'echo hello | tr a-z A-Z\n' | "$MSH")"

# 3) three-stage pipeline (count lines). Quote-free: M19.3a has no quoting, so
#    we use seq to produce the multiline input rather than a quoted printf.
check "pipe3" "3" "$(printf 'seq 3 | cat | wc -l\n' | "$MSH" | tr -d ' ')"

# 4) output redirection then read back with input redirection
printf 'echo data > %s/f\ncat < %s/f\n' "$TMP" "$TMP" | "$MSH" > "$TMP/out1"
check "redir-io" "data" "$(cat "$TMP/out1")"

# 5) append redirection
printf 'echo one > %s/g\necho two >> %s/g\n' "$TMP" "$TMP" | "$MSH" >/dev/null
check "append" "one
two" "$(cat "$TMP/g")"

# 6) builtin cd + pwd
check "cd-pwd" "$TMP" "$(printf 'cd %s\npwd\n' "$TMP" | "$MSH")"

# 7) exit code propagation from the last command
printf 'false\n' | "$MSH"; check "exitcode-false" "1" "$?"

# 8) builtin exit with explicit status
printf 'exit 7\n' | "$MSH"; check "builtin-exit" "7" "$?"

# 9) unknown command -> 127, shell keeps running
check "notfound" "after" "$(printf 'nosuchcmd_xyz\necho after\n' | "$MSH" 2>/dev/null)"

# --- job control (M19.3b, batch mode; no tty required) ---

# 10) a background job appears in `jobs` as Running
jobs_out="$(printf 'sleep 0.3 &\njobs\n' | "$MSH" 2>&1)"
if echo "$jobs_out" | grep -q "Running"; then
    pass=$((pass + 1)); printf 'ok   bg-jobs-running\n'
else
    fail=$((fail + 1)); printf 'FAIL bg-jobs-running: [%s]\n' "$jobs_out"
fi

# 11) a finished background job is reaped and reported Done at the next prompt.
#     A foreground sleep keeps the shell alive until the bg job completes.
done_out="$(printf 'sleep 0.1 &\nsleep 0.4\njobs\n' | "$MSH" 2>&1)"
if echo "$done_out" | grep -q "Done"; then
    pass=$((pass + 1)); printf 'ok   bg-reaped-done\n'
else
    fail=$((fail + 1)); printf 'FAIL bg-reaped-done: [%s]\n' "$done_out"
fi

echo
echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
