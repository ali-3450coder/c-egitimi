# memkit — a small, hardened custom allocator suite (M19.1 capstone)

Three purpose-built allocators, one library, one `make ci` gate. This is the
capstone synthesis of **M07.1** (heap mechanics), **M07.2** (arena/pool), and
**M16.2** (hardened metadata), packaged with the **M18** build/test/CI skeleton.

> The point of a custom allocator is not to beat `malloc` in general — it is to
> beat it on a *specific workload* by dropping the machinery you do not need
> (bins, per-block metadata, locking) or by adding the safety you do need
> (guards). memkit shows both.

## When to use which

| Allocator | Alloc | Free            | Fragmentation | Best for |
|-----------|-------|-----------------|---------------|----------|
| **arena** | O(1)  | bulk only (reset/rewind) | none      | many temporaries with a shared lifetime (a parse pass, a request) |
| **pool**  | O(1)  | O(1), validated | none          | many same-size objects, individually recycled (list nodes, packets) |
| **guard** | O(1)* | O(1)*, checked  | malloc's      | general buffers exposed to untrusted input, where corruption must be *detected* |

`*` guard wraps `malloc`, so its asymptotics are malloc's plus a constant.

## Architecture

```
+----------------------------------------------------------+
|                        memkit                            |
|                                                          |
|  arena.[ch]   pool.[ch]           guard.[ch]             |
|  bump cursor  fixed-size          malloc + guards        |
|  +marker      free-list           [magic|size|canary]    |
|               +validated free      user  [trailer canary]|
+----------------------------------------------------------+
        |            |                     |
     caller buf   caller buf            malloc (libc)
```

- **arena**: one cursor into a caller-owned buffer. `arena_mark()` /
  `arena_rewind()` give scoped (nested) lifetimes; `arena_reset()` reclaims all.
- **pool**: caller buffer carved into equal blocks threaded on an intrusive
  free list. `pool_free()` validates bounds + block alignment before trusting a
  pointer, so a foreign/misaligned pointer is *rejected*, not followed.
- **guard**: inline metadata (`magic | size | front canary`) + a trailing
  canary, all in one `malloc`. Overflow → canary mismatch; UAF/double-free →
  poison + `magic` check; array overflow → checked multiply. Corruption ⇒ abort.

## Build & test

```bash
make           # build libmemkit.a + demo
make test      # unit tests (fails the build on any assertion)
make demo      # integration walk-through
make bench     # malloc vs arena vs pool timing
make ci        # verify -> test -> asan -> analyze   (local CI gate)
CC=clang make ci   # second-compiler matrix
```

Strict flags: `-std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion`.
Clean under ASan + UBSan and valgrind by construction.

## Threat model (attacker's view — Bolum 8)

A custom allocator moves the metadata into *your* code, so its bugs become
*your* exploit primitives:

- **arena/pool have no inline metadata to corrupt on the hot path**, but a use
  of a pointer after `arena_reset()`/`arena_rewind()` is a use-after-free of the
  reused region — the caller owns that discipline.
- **pool's intrusive free list** is the classic tcache-poisoning shape: a write
  past a live block can smash a neighbour's next-pointer. pool keeps live blocks'
  links out of reach and validates freed pointers; a real hardening step is
  safe-linking (XOR the next-pointer with a per-pool secret), as glibc 2.32 does.
- **guard** is the defensive counterpart to the M16.2 lab: it converts heap
  overflow / UAF / double-free / size-overflow into a detected abort. It does
  **not** replace ASan in testing or a hardened system allocator in production
  (GrapheneOS `hardened_malloc`, glibc `GLIBC_TUNABLES`, `MALLOC_CHECK_`).

Real-world stakes: allocator/loader metadata corruption is a live root-cause
class — e.g. **CVE-2023-4911 "Looney Tunables"** (a heap overflow in glibc's
`ld.so` tunables parser → local root). Never continue on a corrupted heap.

## Files

```
arena.[ch]   pool.[ch]   guard.[ch]    the three allocators
test_memkit.c  ctest.h                 unit tests (M18 xUnit contract)
demo.c                                 integration walk-through
bench.c                                real timing evidence
Makefile                               build + local CI
```
