# Lab 3 - sorted doubly linked list

## What was changed

- `insert_in_order` bubbled the new node along and misplaced duplicates (an equal value pushed the new node to the end); `num_nodes` was never updated. Rewritten as a real insertion.

## How it was checked

Lab driver output correct; valgrind clean.

Part of [CS392](../README.md).
