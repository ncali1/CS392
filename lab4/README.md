# Lab 4 - head with read()/write()

## What was changed

- The position counter carried over between `read()` chunks, so files longer than one buffer stopped early (`-n 5000` stopped at line 3735).
- The error message printed `argv[2]` instead of the file name.

Part of [CS392](../README.md).
