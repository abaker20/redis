# CodeCrafters Redis Stages

## 1. Bind to a port (`#jm1`) — Completed
- Listen for TCP connections on port `6379`.

## 2. Respond to PING (`#rg2`) — Completed
- Accept a client connection and reply `+PONG\r\n` (RESP simple string).

## 3. Respond to multiple PINGs (`#wy1`) — Completed
- Loop on the same connection to answer repeated `PING` commands (raw input: `*1\r\n$4\r\nPING\r\n`).
- Reply `+PONG\r\n` for each command.

## 4. Handle concurrent clients (`#zu2`) — Completed
- Handle multiple clients connected simultaneously (e.g., two concurrent `redis-cli PING` requests -> two separate `+PONG\r\n` responses).
- Implementation: single-threaded `poll()` event loop with deferred `new_fds` / `fds_to_remove` updates and per-client `std::unordered_map<int, std::string> read_buffer`.

## 5. Implement the ECHO command (`#qq0`) — In Progress
- Support `ECHO <arg>`, returning `<arg>` encoded as a **RESP bulk string**.
- **Input (RESP Array):** `*2\r\n$4\r\nECHO\r\n$3\r\nhey\r\n` -> `["ECHO", "hey"]`.
- **Output (RESP Bulk String):** `$3\r\nhey\r\n`.
- **Requirements:**
  - Command names are **case-insensitive** (`ECHO`, `echo`, `EcHo`).
  - Argument is randomized (no hardcoding).
  - Recommended: build a proper RESP parser now (reused in later stages).
  - Keep existing `PING` support working (`+PONG\r\n`).
