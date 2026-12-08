# Lab 10 - port scanner

## What was changed

- Terminated the received message at `BUFLEN - 1` instead of at the bytes received; a port that accepted but sent nothing stopped the scan.

## How it was checked

Finds a test server.

Part of [CS392](../README.md).
