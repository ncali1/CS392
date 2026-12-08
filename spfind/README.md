# spfind - sorted pfind with a pipeline

Runs `pfind` piped into `sort` and counts the matches.

## What was changed

- The parent waited for both children before reading the pipe, so any output over 64 KB deadlocked.
- The match count scanned the whole buffer (stale data included) and then subtracted 2 to compensate; it now counts only the bytes read.
- Pipe file descriptors were left open and `pipe()` errors were ignored.

## How it was checked

3,000 matches (about 135 KB of output) complete and are counted exactly.

Part of [CS392](../README.md).
