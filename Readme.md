*This activity has been created as part of the 42 curriculum by flaumond.*

# Codexion

## Description

Codexion is a concurrency simulation inspired by the classic dining philosophers problem. A group of **coders** sit in a circular co-working hub and endlessly cycle through three states — **compiling**, **debugging**, and **refactoring**. Compiling requires holding two USB dongles at once (one on each side, shared with neighboring coders), so coders must compete fairly for this limited shared resource without ever burning out from waiting too long.

The simulation is driven entirely by POSIX threads: one thread per coder, plus a dedicated monitor thread that watches for burnout and for the simulation's normal end condition. Access to dongles is arbitrated by a custom-built priority queue (binary heap), supporting two scheduling policies:

- **fifo** — dongles are granted in strict arrival order.
- **edf** (Earliest Deadline First) — the coder closest to burning out is served first.

The simulation stops as soon as either a coder burns out, or every coder has completed the required number of compiles.

## Instructions

### Compilation

```bash
make
```

This builds the `codexion` binary using `cc` with `-Wall -Wextra -Werror -pthread`.

Other available rules:
```bash
make clean    # remove object files
make fclean   # remove object files and the binary
make re       # rebuild from scratch
```

### Usage

```bash
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

| Argument | Description |
|---|---|
| `number_of_coders` | Number of coders (and number of dongles) |
| `time_to_burnout` | Max time (ms) without starting a compile before burnout |
| `time_to_compile` | Time (ms) spent compiling |
| `time_to_debug` | Time (ms) spent debugging |
| `time_to_refactor` | Time (ms) spent refactoring |
| `number_of_compiles_required` | Simulation stops once every coder reaches this many compiles |
| `dongle_cooldown` | Time (ms) a dongle stays unavailable after being released |
| `scheduler` | `fifo` or `edf` |

Example:
```bash
./codexion 5 3000 500 300 300 5 200 edf
```

### Example output

```
0 1 has taken a dongle
1 1 has taken a dongle
1 1 is compiling
201 1 is debugging
401 1 is refactoring
```

## Resources

- POSIX Threads Programming (LLNL Computing Tutorials) — reference for `pthread_create`, `pthread_mutex_t`, `pthread_cond_t` usage
- `man pthread_mutex_lock`, `man pthread_cond_wait`, `man pthread_cond_timedwait` — local manual pages
- Dining Philosophers Problem — background reading on deadlock and starvation in resource-sharing systems
- Binary heap / priority queue — standard algorithm reference for the FIFO/EDF scheduler implementation

**AI usage:** An AI assistant (Claude) was used throughout this project as a guided-learning tool. This was used for structuring the work, understanding and debugging concurrency issues (a cooldown-related deadlock caught via testing, and a data race on the shared stop flag caught via `helgrind`), and validating the implementation through targeted test scenarios (burnout, single-coder edge case, cooldown timing). AI did not generate unreviewed code drops. And help for redaction of this README and with normalisation of the function

## Blocking cases handled

- **Deadlock prevention (Coffman's conditions):** a coder never acquires its two dongles one at a time. Instead, a coder registers a single request in a shared priority queue and only takes both dongles atomically once it is at the front of the queue *and* both dongles are confirmed free. This removes the classic "everyone grabs their left dongle" deadlock, since no coder ever holds one dongle while waiting indefinitely for the other.
- **Starvation prevention:** access is arbitrated centrally through the FIFO/EDF scheduler — a coder can never be skipped over by one with lower priority. In EDF mode, the coder closest to burnout is always served next, guaranteeing liveness under feasible parameters.
- **Missed-wakeup / cooldown deadlock:** an early implementation used `pthread_cond_wait` with no timeout, which could leave every coder asleep forever if the dongle cooldown was still running when the broadcast fired (no coder was ready to compile at that instant, so no further broadcast would ever occur). This was fixed by switching to `pthread_cond_timedwait` with a short periodic wakeup, so coders re-check their eligibility on their own even without an external signal.
- **Cooldown handling:** each dongle stores its release timestamp; a dongle is only considered available once `now - released_at >= dongle_cooldown`, checked before granting compile access.
- **Precise burnout detection:** a dedicated monitor thread polls every coder's `last_compile_start` timestamp at a short interval (1ms), guaranteeing the burnout log is emitted within the 10ms precision window required by the subject.
- **Log serialization:** all log writes go through a single dedicated mutex, guaranteeing that two threads can never interleave partial lines in the output.
- **Single-coder edge case:** with only one coder (and therefore only one dongle), the "left" and "right" dongle indices collapse to the same dongle. This is explicitly detected and treated as "never compilable," correctly leading to burnout, as required by the subject.

## Thread synchronization mechanisms

- **`heap_mutex`** protects both the scheduling priority queue and the dongles' state (`taken` / `released_at`). These two pieces of shared state are always modified together as part of the same acquire/release transaction, so a single mutex avoids inconsistent intermediate states without needing careful multi-mutex lock ordering.
- **`coder_mutex`** protects each coder's mutable state (`last_compile_start`, `nb_compilation`, `state`, `burn_out`), read by both the coder's own thread and the monitor thread concurrently.
- **`stop_mutex`** protects the shared `breaking` flag, read by every coder thread and the monitor, written only by the monitor. All reads go through a small accessor function that locks, reads, and unlocks, ensuring the flag is never read as a stale or torn value — this was validated with `helgrind`.
- **`log_mutex`** serializes all `printf` calls used for state-change logging.
- **`dongle_cond`** (condition variable) lets a coder sleep instead of busy-waiting while it is not yet its turn. It is woken via `pthread_cond_broadcast` whenever a dongle is released or the simulation stops, and via periodic timeout (`pthread_cond_timedwait`) to independently re-check cooldown expiry.

Race conditions were prevented by ensuring every read or write of shared state goes through its corresponding mutex, with no direct unprotected access to shared struct fields from more than one thread. This was verified with `valgrind --tool=helgrind`, which initially caught an unprotected read of the shared stop flag; after routing all reads through a locked accessor function, the tool reported zero errors. Memory safety and the absence of leaks were separately verified with `valgrind --leak-check=full` (0 leaks, 9 allocations/9 frees).
