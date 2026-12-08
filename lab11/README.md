# Lab 11 - processes, shared memory and semaphores

## What was changed

- The shared sum was never set to 0; a failed fork skipped waiting for the child already started; the semaphore id defaulted to 0, so cleanup could delete an unrelated semaphore.

Part of [CS392](../README.md).
