# mini-kv

A Redis-style key-value store in C++17, built in 7 days.

## Status

- Day 1: Implemented in-memory SET/GET/DEL operations.
- Day 2: Organized database logic using a `KVStore` class.
- Day 3: Added file-based persistence using an Append-Only File (AOF).
- Day 4: Added support for values containing spaces using length-prefixed storage and implemented recovery from incomplete records.

## Commands

| Command | Meaning | Output |
|---|---|---|
| `SET key value` | Store a value under a key | `OK` |
| `GET key` | Fetch the value | The value, or `(nil)` |
| `DEL key` | Delete a key | `1` if deleted, `0` if not found |
| `EXIT` | Quit the program | |

## How it works

- Data is stored in memory using a hash map (`unordered_map`).
- Every successful SET and DEL operation is also appended to `data.aof`.
- On startup, the program replays the saved operations to reconstruct the database.
- Keys and values are stored along with their lengths (length-prefixed storage).
- This allows values containing spaces to be stored and retrieved correctly.
- The program uses binary file handling to read and write exact numbers of characters.
- During startup, incomplete trailing records are detected and removed to preserve previously completed records.

## Example AOF File

The AOF file stores operations along with their lengths.

For example, executing:

    SET name Vaishnavi
    SET city Calicut
    DEL name

Produces:

    SET 4 name 9 Vaishnavi
    SET 4 city 7 Calicut
    DEL 4 name

Here, the numbers represent the lengths of the keys and values.

## Build and Run

Compile:

    g++ -std=c++17 -Wall -Wextra main.cpp -o kv

Run:

    ./kv

## Current Limitations

- Keys must be single words (spaces in keys are not supported).
- Empty keys and empty values are not supported.
- The AOF file keeps growing because every successful SET and DEL operation is appended.
- There is no file compaction mechanism yet.
- File-opening and writing errors are not fully handled.

## Technologies and Concepts Used

- C++17
- Object-Oriented Programming
- STL (`unordered_map`, `string`)
- File Handling (`ifstream`, `ofstream`)
- Append-Only File (AOF)
- String Streams (`istringstream`)
- Binary File Handling
- Length-Prefixed Storage
- C++ Filesystem Library
- File Recovery and Error Handling