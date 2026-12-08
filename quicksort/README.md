# Generic quicksort with function pointers

`sort` reads ints, doubles or strings from a file and sorts them.

## How to run

```bash
./sort [-i|-d] file
```

## What was changed

- `swap` only ran when the size was 0 and then recursed forever, so nothing was ever swapped; `lomuto` partitioning was also wrong. Rewrote both inside the given structure.
- Arrays were sized 64 for up to 1024 lines (stack overflow); string mode printed the unsorted list; memory was never freed; error messages lacked newlines.

## How it was checked

ints, doubles and strings sort correctly; valgrind clean.

Part of [CS392](../README.md).
