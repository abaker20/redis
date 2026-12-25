# Redis Clone (C++) — Session Log

Detailed date-stamped engineering log for `codecrafters-redis-cpp`. Complements [STAGES.md](STAGES.md) (stage checklist) and [NOTES.md](NOTES.md) (deeper engineering notes). Every coding/coaching session appends a new dated block below.

**AI Assistance Scale:** `Independent` | `Hints` | `Pair-coded` | `AI-generated`

---

## Sessions

### 2026-12-20 — Repo Init & Stages 1–3 (`#jm1`, `#rg2`, `#wy1`)
- **Commits:** `ad59cf7`, `a101de2`, `d5d1d48`, `35d1748`
- **What changed:** Initialized CodeCrafters C++ repo; bound TCP port `6379`, responded `+PONG\r\n` to single and repeated `PING` commands on one connection.
- **Bug / trade-off learned:** *(Backfilled from git history + `STAGES.md` — no session note recorded.)*
- **AI assistance:** Unrecorded (backfilled from git history).
- **Next step:** Support multiple concurrent clients (`#zu2`).

### 2026-12-22 — Stages 4–5 (`#zu2` event loop & `#qq0` `ECHO` + RESP parser)
- **Commits:** `f26be79`, `722d286`, `258c89b`
- **What changed:** Added single-threaded `poll()` event loop with deferred `new_fds`/`fds_to_remove` updates and per-client `read_buffer`; split RESP parsing (`src/resp.hpp`/`src/resp.cpp`) and case-insensitive command dispatch (`src/commands.hpp`/`src/commands.cpp`) to support `ECHO`.
- **Bug / trade-off learned:** Handled `revents` cases and `recv()` return codes (`> 0`, `0`, `-1` with `EAGAIN`/`EWOULDBLOCK`/`EINTR`); added bounds/empty-buffer checks so partial TCP reads return `Incomplete` instead of reading out of bounds. Chose single-threaded `poll()` over threads to avoid race conditions and thread overhead at the cost of blocking on slow commands.
- **AI assistance:** Unrecorded (backfilled from git history + `NOTES.md`).
- **Next step:** Stage 6 (`#la7`) — implement `SET <key> <value>` (`+OK\r\n`) and `GET <key>` (bulk string or `$-1\r\n`).
