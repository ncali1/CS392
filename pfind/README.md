# pfind - find files by permissions

Recursively lists files whose permission string matches, e.g. `rw-r--r--`.

## How to run

```bash
./pfind -d <directory> -p <permissions>
```

## What was changed

- Each entry was stat'ed by its bare name, relative to the current directory instead of the one being searched.
- Argument parsing counted positions by hand and broke when `-p` came before `-d`; it now uses `getopt`'s `optarg`.
- The permission string was never NUL-terminated.
- Unreadable directories are reported with the real error instead of guessing from the permission bits; `S_ISDIR` replaces `d_type` (which can be unknown).

## How it was checked

Matches in nested directories, both argument orders, bad strings and options.

Part of [CS392](../README.md).
