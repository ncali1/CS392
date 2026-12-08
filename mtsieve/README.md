# Multithreaded segmented sieve

Counts primes with at least two 3 digits, splitting the range across threads.

## What was changed

- The counting loop used offsets 2..length instead of 0..length-1 (skipping the first two numbers and reading one past the end).
- Two sieve loop bounds used `<` where `<=` was needed. Together these gave wrong counts (788 instead of 786 for 1000-50000).
- Two of the three option flags were uninitialized; failures returned `false` (= success); threads that were never created were joined.

## How it was checked

Matches a brute-force count, e.g. 12757 for 2..1,000,000.

Part of [CS392](../README.md).
