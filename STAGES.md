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

## 5. Implement the ECHO command (`#qq0`) — Completed
- Support `ECHO <arg>`, returning `<arg>` encoded as a **RESP bulk string** (`$<len>\r\n<arg>\r\n`).
- Built `src/resp.hpp`/`src/resp.cpp` (`parse_command`) returning `ParseStatus` (`Ok`/`Incomplete`/`Error`), `args`, and `bytes_consumed`, plus `src/commands.hpp`/`src/commands.cpp` (`handle_command`) with case-insensitive command dispatch.

## 6. Implement the SET & GET commands (`#la7`) — In Progress
- `SET <key> <value>` → stores key/value, replies `+OK\r\n` (RESP simple string). Extra options (`EX`, `PX`) come in a later stage.
- `GET <key>` → replies with value encoded as a **RESP bulk string** (`$<len>\r\n<value>\r\n`), or null bulk string (`$-1\r\n`) if the key does not exist.
- Keys and values are randomized (no hardcoding).
