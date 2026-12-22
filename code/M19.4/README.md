# ehttp — a concurrent epoll HTTP/1.1 server (M19.4 capstone)

The final M19 project and the capstone of Tier 5's network track: **one thread,
an epoll event loop, many simultaneous HTTP clients.** Synthesis of M15.2
(non-blocking/epoll/reactor/deadline), M15.1 (framing/short I/O), M12.4
(request parsing), M13.2 (graceful shutdown via self-pipe).

> High concurrency here is not threads — it is **non-blocking sockets + epoll
> readiness + a per-connection state machine**. Thousands of half-finished
> requests interleave on a single thread that never blocks.

## Features

- Non-blocking listener + clients, `epoll` readiness loop (O(ready), C10K-style)
- Per-connection state machine (READING → WRITING), own read/write buffers
- Incremental HTTP/1.1 parser: request line + headers + `Content-Length`,
  `\r\n\r\n` framing
- Routing: `GET`/`HEAD` `/` and `/hello` → 200; unknown path → 404; other
  method → 405; malformed → 400
- **HTTP/1.1 keep-alive** (persistent connections; `Connection: close` honoured)
- **Per-connection deadline** → Slowloris defense (Bolum 8)
- **Graceful shutdown** on SIGINT/SIGTERM via the self-pipe trick

## Architecture

```
  epoll_wait ─┬─ listener ready ─► accept4() drain ─► conn_alloc + arm EPOLLIN
              ├─ signal pipe   ─► set running=0 (graceful shutdown)
              └─ connection    ─► EPOLLIN : conn_fill -> http_parse -> serve
                                  EPOLLOUT: conn_flush (finish partial write)
     after each wait: deadline sweep closes idle/slow connections (Slowloris)

  data.ptr always points at something whose FIRST field is `enum ev_kind`,
  so one read (EV_LISTEN / EV_SIGNAL / EV_CONN) dispatches the event.
```

Files: `http.[ch]` (parser + response), `conn.[ch]` (per-conn state + non-block
I/O), `server.c` (epoll loop + routing + deadline + shutdown).

## Build, run, test

```bash
make                        # build ./ehttp
./ehttp                     # prints: ehttp: listening on 127.0.0.1:<port>
curl http://127.0.0.1:<port>/hello
make test                   # parser unit tests + REAL curl integration
make ci                     # verify -> test -> asan -> analyze
CC=clang make ci
EHTTP_DEADLINE_MS=500 ./ehttp   # shorter Slowloris deadline (see slowloris_test.sh)
```

## Limitations (deliberate)

- Static in-memory routes only (no filesystem serving); no TLS; no chunked
  transfer-encoding; no request pipelining (one request per read cycle).
- Level-triggered epoll (simpler than edge-triggered; M15.2 covers ET+drain).

## Security note (Bolum 8)

- **Slowloris** (holding connections open with trickled bytes): defeated by the
  per-connection **deadline sweep** — a slow client that never completes a
  request is dropped. CVE-2007-6750 (Apache).
- **Request smuggling** (CWE-444): ambiguous `Content-Length`/framing between a
  proxy and origin. ehttp parses one well-defined framing; real deployments must
  reject conflicting length signals. CVE-2025-55315 (Kestrel).
- **Resource exhaustion** (CWE-400): bounded per-connection buffer
  (`CONN_BUFCAP`) rejects oversized headers; a connection cap sheds load when the
  pool is full. `SIGPIPE` is ignored so a dead peer cannot kill the server.
- The `SIGINT`/`SIGTERM` handler is **async-signal-safe** (writes one byte to a
  self-pipe), the regreSSHion discipline (CVE-2024-6387, M13.2).
