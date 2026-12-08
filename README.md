# CS 392 - Systems Programming (C)

Labs and assignments on files and permissions, processes, pipes, signals, threads, shared memory, sockets and a mini shell.

## How to run

```bash
cd minishell && make && ./minishell
```

## Projects

| Project | Changes | Checked |
|---|---|---|
| [Mini shell](minishell/) | 4 fixes | Scripted sessions, Ctrl-C at the prompt and during a running program. |
| [pfind](pfind/) | 4 fixes | Matches in nested directories, both argument orders, bad strings and options. |
| [spfind](spfind/) | 3 fixes | 3,000 matches (about 135 KB of output) complete and are counted exactly. |
| [Chat client](chatclient/) | 4 fixes | Two clients through the server: join, message, `bye`. |
| [Chat server (provided)](chatserver/) | 2 fixes | - |
| [Multithreaded segmented sieve](mtsieve/) | 3 fixes | Matches a brute-force count, e.g. 12757 for 2..1,000,000. |
| [Generic quicksort with function pointers](quicksort/) | 2 fixes | ints, doubles and strings sort correctly; valgrind clean. |
| [Lab 2](lab2/) | 1 fix | - |
| [Lab 3](lab3/) | 1 fix | Lab driver output correct; valgrind clean. |
| [Lab 4](lab4/) | 2 fixes | - |
| [Lab 5](lab5/) | 1 fix | Matches `ls -l`. |
| [Lab 6](lab6/) | 1 fix | - |
| [Lab 7](lab7/) | 1 fix | - |
| [Lab 8](lab8/) | 1 fix | - |
| [Lab 9](lab9/) | 1 fix | - |
| [Lab 10](lab10/) | 1 fix | Finds a test server. |
| [Lab 11](lab11/) | 1 fix | - |
| [Lab 12](lab12/) | none needed | - |

## Changes in detail

The original code and structure were kept; each item below says what was wrong and what was done.

### Mini shell

Folder: [`minishell/`](minishell/)

A small shell with `cd`, `exit` and running programs.

- Pressing Ctrl-C while a program ran made `wait()` fail with EINTR, and the shell treated that as fatal and exited. It now keeps waiting.
- Ctrl-D (end of input) looped forever on stale input; it now exits.
- Input was read with one `read()`, so piped commands arrived glued together; it now reads one line at a time with `fgets` (Ctrl-C at the prompt still gives a fresh prompt).
- `getpwuid` failing led to a NULL dereference; `cd ~/dir` now works; tabs separate arguments.

*Checked:* Scripted sessions, Ctrl-C at the prompt and during a running program.

### pfind - find files by permissions

Folder: [`pfind/`](pfind/)

Recursively lists files whose permission string matches, e.g. `rw-r--r--`.

- Each entry was stat'ed by its bare name, relative to the current directory instead of the one being searched.
- Argument parsing counted positions by hand and broke when `-p` came before `-d`; it now uses `getopt`'s `optarg`.
- The permission string was never NUL-terminated.
- Unreadable directories are reported with the real error instead of guessing from the permission bits; `S_ISDIR` replaces `d_type` (which can be unknown).

*Checked:* Matches in nested directories, both argument orders, bad strings and options.

### spfind - sorted pfind with a pipeline

Folder: [`spfind/`](spfind/)

Runs `pfind` piped into `sort` and counts the matches.

- The parent waited for both children before reading the pipe, so any output over 64 KB deadlocked.
- The match count scanned the whole buffer (stale data included) and then subtracted 2 to compensate; it now counts only the bytes read.
- Pipe file descriptors were left open and `pipe()` errors were ignored.

*Checked:* 3,000 matches (about 135 KB of output) complete and are counted exactly.

### Chat client

Folder: [`chatclient/`](chatclient/)

Connects to the chat server, sends and receives messages.

- The server IP argument was ignored (hard-coded 127.0.0.1), and the address was zeroed right after being parsed.
- An invalid username was rejected but the client connected anyway.
- The handlers' return values were ignored, so `bye` did not exit and a lost server made the loop spin forever.
- An out-of-range port printed an error but continued; the header comment used `#` lines.

*Checked:* Two clients through the server: join, message, `bye`.

### Chat server (provided)

Folder: [`chatserver/`](chatserver/)

Instructor-provided server used with the client.

- `SO_REUSEADDR` was set from an uninitialized variable.
- `recv` could write one byte past the input buffer.

### Multithreaded segmented sieve

Folder: [`mtsieve/`](mtsieve/)

Counts primes with at least two 3 digits, splitting the range across threads.

- The counting loop used offsets 2..length instead of 0..length-1 (skipping the first two numbers and reading one past the end).
- Two sieve loop bounds used `<` where `<=` was needed. Together these gave wrong counts (788 instead of 786 for 1000-50000).
- Two of the three option flags were uninitialized; failures returned `false` (= success); threads that were never created were joined.

*Checked:* Matches a brute-force count, e.g. 12757 for 2..1,000,000.

### Generic quicksort with function pointers

Folder: [`quicksort/`](quicksort/)

`sort` reads ints, doubles or strings from a file and sorts them.

- `swap` only ran when the size was 0 and then recursed forever, so nothing was ever swapped; `lomuto` partitioning was also wrong. Rewrote both inside the given structure.
- Arrays were sized 64 for up to 1024 lines (stack overflow); string mode printed the unsorted list; memory was never freed; error messages lacked newlines.

*Checked:* ints, doubles and strings sort correctly; valgrind clean.

### Lab 2 - strings and pointers

Folder: [`lab2/`](lab2/)

- `my_strcpy` returned a pointer to the end of the copy instead of its start; `scanf` had no length limit.

### Lab 3 - sorted doubly linked list

Folder: [`lab3/`](lab3/)

- `insert_in_order` bubbled the new node along and misplaced duplicates (an equal value pushed the new node to the end); `num_nodes` was never updated. Rewritten as a real insertion.

*Checked:* Lab driver output correct; valgrind clean.

### Lab 4 - head with read()/write()

Folder: [`lab4/`](lab4/)

- The position counter carried over between `read()` chunks, so files longer than one buffer stopped early (`-n 5000` stopped at line 3735).
- The error message printed `argv[2]` instead of the file name.

### Lab 5 - permission string

Folder: [`lab5/`](lab5/)

- Every permission bit was shifted by one column (the `r` column showed the write bit, and so on).

*Checked:* Matches `ls -l`.

### Lab 6 - fork and exec

Folder: [`lab6/`](lab6/)

- A failed fork exited instead of continuing; the wait loop printed the wrong PIDs; `argv[0]` was empty.

### Lab 7 - popen

Folder: [`lab7/`](lab7/)

- Opened a pipe with `popen` but then read `/proc/cpuinfo` directly, so the pipe was never used.

### Lab 8 - signals

Folder: [`lab8/`](lab8/)

- `sa_mask` was uninitialized; `atoi` accepted input like `5abc`.

### Lab 9 - threads summing an array

Folder: [`lab9/`](lab9/)

- Freed the array on the thread-creation error path.

### Lab 10 - port scanner

Folder: [`lab10/`](lab10/)

- Terminated the received message at `BUFLEN - 1` instead of at the bytes received; a port that accepted but sent nothing stopped the scan.

*Checked:* Finds a test server.

### Lab 11 - processes, shared memory and semaphores

Folder: [`lab11/`](lab11/)

- The shared sum was never set to 0; a failed fork skipped waiting for the child already started; the semaphore id defaulted to 0, so cleanup could delete an unrelated semaphore.

### Lab 12 - shared libraries

Folder: [`lab12/`](lab12/)

No changes were needed.

### Repository housekeeping

Compiled binaries that had been committed were removed and are ignored by git (`make` rebuilds them). The instructor-provided binaries `chatclient_drb`, `lab10/server` and `lab6/randomsleep` were kept.
