# Mini shell

A small shell with `cd`, `exit` and running programs.

## What was changed

- Pressing Ctrl-C while a program ran made `wait()` fail with EINTR, and the shell treated that as fatal and exited. It now keeps waiting.
- Ctrl-D (end of input) looped forever on stale input; it now exits.
- Input was read with one `read()`, so piped commands arrived glued together; it now reads one line at a time with `fgets` (Ctrl-C at the prompt still gives a fresh prompt).
- `getpwuid` failing led to a NULL dereference; `cd ~/dir` now works; tabs separate arguments.

## How it was checked

Scripted sessions, Ctrl-C at the prompt and during a running program.

Part of [CS392](../README.md).
