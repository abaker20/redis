
## Stage: Implement the SET & GET Commands

- **How it works:** Keys and values are stored in an `std::unordered_map<std::string, std::string>`. `SET` assigns `store[args[1]] = args[2]` and returns `+OK\r\n`; `GET` looks up `args[1]` and returns its bulk-string value or `$-1\r\n` if missing.
- **One bug I hit & fixed:** Initially tried `auto it = store[args[1]]` to check existence, which returns a value reference (and inserts an empty entry if missing) instead of an iterator. Switched to `auto it = store.find(args[1])` and checked `it == store.end()`.
- **Design trade-off:** Passed `store` by non-const reference (`&`) from `main` into `handle_command` instead of using a global variable—keeps ownership explicit in `main` and avoids hidden global state.

