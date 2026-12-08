# Chat client

Connects to the chat server, sends and receives messages.

## How to run

```bash
./chatclient <server IP> <port>
```

## What was changed

- The server IP argument was ignored (hard-coded 127.0.0.1), and the address was zeroed right after being parsed.
- An invalid username was rejected but the client connected anyway.
- The handlers' return values were ignored, so `bye` did not exit and a lost server made the loop spin forever.
- An out-of-range port printed an error but continued; the header comment used `#` lines.

## How it was checked

Two clients through the server: join, message, `bye`.

Part of [CS392](../README.md).
