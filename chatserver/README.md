# Chat server (provided)

Instructor-provided server used with the client.

## What was changed

- `SO_REUSEADDR` was set from an uninitialized variable.
- `recv` could write one byte past the input buffer.

Part of [CS392](../README.md).
