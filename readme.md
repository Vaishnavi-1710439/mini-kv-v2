# mini-kv

A Redis-style key-value store in C++17, built in 7 days.

## Status
- Day 1: in-memory SET/GET/DEL
- Day 2: logic moved into a KVStore class
- Day 3: data saved to a file (append-only log) and reloaded on restart

## Commands
| Command | Meaning | Output |
|---|---|---|
| `SET key value` | Store a value under a key | `OK` |
| `GET key` | Fetch the value | the value, or `(nil)` |
| `DEL key` | Delete a key | `1` if deleted, `0` if not found |
| `EXIT` | Quit | |

## How it works
- Data is kept in memory in a hash map (`unordered_map`).
- Every SET and DEL is also appended as one line to `data.aof` (an append-only log).
- On startup, the program replays `data.aof` from top to bottom to rebuild the data.

Example `data.aof`:

    SET name vaishnavi
    SET city calicut
    DEL name

## Build and run
    g++ -std=c++17 -Wall -Wextra -o kv main.cpp
    ./kv

## Known limits (fixed in later days)
- Values must be a single word (Day 4)
- The log grows forever (Day 5)