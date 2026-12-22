# Redis Clone — Engineering Notes

## Stage: Handle Multiple Clients (Event Loop with `poll()`)

- **How it works:** This works by sequentially checking all open sockets (file descriptors) to see whether they are ready for I/O rather than having multiple threads open at once. When adding or closing sockets, we defer those changes until after each iteration of the loop so we don't break iteration or indexing.
- **One bug I hit & fixed:** Figuring out which `revents` states needed to be evaluated differently and why, plus understanding what the different return values of `recv()` mean (`> 0` bytes read, `0` clean disconnect, `-1` `EAGAIN`/`EWOULDBLOCK`/`EINTR` vs. real error) and how to handle each one.
- **Design trade-off:** Using a single-threaded event loop over threads means very large/slow commands can block other clients and create backlogs, but it avoids complex concurrency rules for shared reads/writes (race conditions), lowers code complexity down the line, and reduces thread/CPU overhead.

## Stage: Implement the ECHO Command (RESP Parser + Command Handler)

- **How it works:** Incoming bytes are parsed by `parse_command` into an `args` vector (with status and `bytes_consumed`). `handle_command` then inspects the command name, executes the matching logic, and returns the RESP-formatted response string.
- **One bug I hit & fixed:** Checking `buffer.empty()` before accessing `buffer[0]` so I don't read out of bounds, and checking bounds before slicing so an incomplete TCP message returns `Incomplete` instead of reading past the end of the buffer.
- **Design trade-off:** Split `parse_command` and `handle_command` into separate modules (`resp.cpp` / `commands.cpp`) instead of keeping everything inside the `poll()` loop—more files upfront, but cleaner separation of concerns, easier to read, and reusable for future commands and persistence/replication.
