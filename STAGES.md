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

## 6. Implement the SET & GET commands (`#la7`) — Completed
- `SET <key> <value>` stores key/value in an `std::unordered_map<std::string, std::string>` passed by reference to `handle_command`, replies `+OK\r\n`.
- `GET <key>` uses `store.find(key)` and replies `$<len>\r\n<value>\r\n`, or `$-1\r\n` if missing (empty string values return `$0\r\n\r\n`).

## 7. Expiry (`#yz1`) — In Progress
- Support `SET <key> <value> PX <milliseconds>` (options are case-insensitive: `PX`, `px`, `pX`; `EX <seconds>` easy bonus).
- Immediate `GET <key>` returns `$<len>\r\n<value>\r\n`.
- After the expiry elapses, `GET <key>` returns `$-1\r\n`.
