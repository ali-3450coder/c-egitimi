# msh — a mini shell (M19.3 capstone)

A small POSIX shell that parses a command line into a pipeline and runs it with
pipes, redirection, builtins **and job control**. Built in two rounds:
**M19.3a** (parser + pipeline + redirection + builtins) and **M19.3b** (process
groups, terminal control, signals, background jobs). Synthesis of M13.1
(fork/exec/wait, setpgid), M13.2 (signals, async-signal-safety), M09 (pipe/dup2),
M12.4 (tokenizing), M19.1 (arena for per-line parse memory).

## Features

- Pipelines of arbitrary length: `a | b | c`
- Redirection: `<`, `>`, `>>` (glued or spaced: `echo hi>log`)
- Builtins (run in the shell): `cd`, `pwd`, `exit [code]`, `jobs`, `fg`, `bg`
- Background jobs: `sleep 5 &`, tracked in a jobs table, reaped and reported
- Job control: each pipeline is a process group; `Ctrl-Z` stops the foreground
  job, `fg`/`bg` resume it (via SIGCONT); the shell hands the terminal to the
  foreground job with `tcsetpgrp`
- Async-signal-safe `SIGCHLD` handler (sets a flag; reaping at the prompt)
- Interactive (`msh> ` prompt on a tty) **and** batch mode (piped stdin)

## Grammar

```
line     := pipeline [ '&' ]
pipeline := command ( '|' command )*
command  := ( WORD | '<' WORD | '>' WORD | '>>' WORD )+
```

## Architecture

```
  stdin ─► shell.c (REPL + job-control init + SIGCHLD reaper)
             │  line
             ▼
         parser.c ─► struct pipeline { cmds[], ncmds, background }   (arena-backed)
             ▼
         exec.c ── fork per stage ── pipe() between stages ── dup2 redirs
             │        setpgid: all children share one pgid = a JOB
             │        interactive: tcsetpgrp(term, job)  (skipped in batch)
             ▼
         jobs.c (table: id, pgid, state RUNNING/STOPPED/DONE)
         signals.c (shell ignores SIGINT/TSTP/…; AS-safe SIGCHLD flag)
         builtins.c (cd/pwd/exit/jobs/fg/bg, in the shell)
```

## Build & test

```bash
make            # build ./msh
make test       # parser + job-table unit tests, jobctl demo, shell integration
make ci         # verify -> test -> asan -> analyze
CC=clang make ci
echo 'sleep 0.2 &' | ./msh    # background a job
```

## ⚠️ Terminal (tty) note

Full interactive job control needs a **controlling terminal**: `tcsetpgrp`
handoff, `Ctrl-Z`(SIGTSTP) and `Ctrl-C`(SIGINT) from the keyboard. In a
non-interactive environment (CI / automated tests) there is no tty, so those paths
are `isatty`-guarded and skipped. **Background jobs, the jobs table, SIGCHLD
reaping, and the SIGSTOP/SIGCONT machinery behind `fg`/`bg` still work and are
tested in batch mode** (see `jobctl_demo` and `test_shell.sh`).

## Limitations (deliberate)

- **No quoting / globbing / variable expansion** — a WORD is a run of non-space,
  non-operator characters.
- Builtins in a pipeline run as external programs; a lone builtin runs in the
  shell so `cd` actually changes directory.

## Security note (Bolum 8)

`msh` parses the line itself and passes arguments to `execvp` **literally** — it
never re-interprets them through a second shell, structurally avoiding the
`system()`/`popen()` command-injection class (CWE-78, M13.1). The `SIGCHLD`
handler is **async-signal-safe** (flag only) — the unsafe alternative is the
regreSSHion class (CVE-2024-6387, M13.2). Every shell feature is attack surface
(Shellshock, CVE-2014-6271).
