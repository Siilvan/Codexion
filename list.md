# Codexion: Final Design Summary

A reference for the agreed design: threads, mutexes, condition variables and a heap-based scheduler.

## 1. The big picture

This is the Dining Philosophers problem with extra requirements: cooldowns, two scheduling policies, a precise burnout monitor, and strict logging.

- **Coders** are threads, one per coder. Each loops: get both dongles, compile, debug, refactor, repeat.
- **The monitor** is one extra thread. It watches the coders and stops the simulation.
- **Dongles** are plain data (structs in an array), not threads. Each has its own mutex, condition variable, and waiting queue.
- **All shared state** lives in structs passed to threads via `void *arg`. No globals.
- **Deadlock strategy:** take both dongles or none. A coder never holds one dongle while waiting for the other.
- **Starvation strategy:** each dongle has a priority queue (heap). The lowest key goes first. For fifo the key is arrival order, for edf it is the burnout deadline.

## 2. Data structures

Current structs, with the changes still needed.

**`t_settings`** holds the parsed arguments: number of coders, burnout, compile, debug and refactor times, compiles required, cooldown, scheduler. It must be defined before `t_sim_data`.

**`t_order`** is one queue entry: `key` and `coder_id`. Comparison is by `key` first, then `coder_id` as the tie-break.

**`t_dongle`**

- `owner_id` (or a simple “taken” flag)
- `use_from`: the millisecond timestamp when the cooldown ends (a `long`)
- `orders[2]`: the heap storage. A dongle is only wanted by its two neighbors, so capacity 2 is enough.
- **Still needed:** a `count` field for the heap size, and probably a dongle `id`/index for lock ordering
- `cond` and `lock`

**`t_sim_data`**

- `stop_sim` (the actual int flag)
- `sim_start`
- `coders` and `dongles` arrays, so the monitor can reach everything
- `conf` (settings)
- `print_lock`
- `lock`: protects `stop_sim`
- **Still needed:** a forward declaration of `t_coder` to break the circular definition

**`t_coder`**

- `id`, `compile_count`, `compile_start` (a `long`)
- `l_dongle`, `r_dongle`, `sim_data`
- `lock`: protects `compile_start` and `compile_count`, since the monitor reads them while the coder writes them
- `status` is optional. You may not need it, since the coder’s loop already encodes its state.

## 3. What each mutex guards

| Mutex | Protects |
| --- | --- |
| `dongle.lock` | that dongle’s owner, `use_from`, heap, `count` |
| `coder.lock` | `compile_start`, `compile_count` |
| `sim_data.lock` | `stop_sim` |
| `print_lock` | the output (and the stop check around printing) |

**Nesting rules** (decide these once and never break them):

1. Dongle locks may be held together, always lowest index first.
2. `coder.lock`, `sim.lock` and `print_lock` are “leaf” locks. Take them briefly and never take anything else while holding them.
3. Never hold a dongle lock while waiting on `print_lock`, or the reverse.

## 4. Startup

1. Parse and validate the arguments (see section 11).
2. Allocate the coder and dongle arrays.
3. Initialize every mutex and condition variable.
4. Record `sim_start`. Set every coder’s `compile_start = sim_start`, since the burnout clock starts at the simulation start.
5. Wire the coders: coder `N` gets its left and right dongle, and the last coder wraps around.
6. Create the coder threads, then the monitor thread. Handle `pthread_create` failures by stopping and cleaning up what already exists.
7. `main` joins everything, then destroys and frees.

## 5. A coder’s life (the loop)

Repeat until the stop flag is set:

1. **Request dongles** (section 6). This blocks until the coder gets both or the simulation stops.
2. **Compile.** Update `compile_start` to now under `coder.lock`. Log “has taken a dongle” twice, then “is compiling”. Sleep `time_to_compile`.
3. **Release both dongles** (section 7). Increment `compile_count` under `coder.lock`.
4. **Debug.** Log, then sleep `time_to_debug`.
5. **Refactor.** Log, then sleep `time_to_refactor`.
6. Go back to step 1.

All sleeping is done through one helper that sleeps in **small slices** (about 1 ms) and checks the stop flag between slices. This helps meet the 10 ms burnout precision and means a coder never oversleeps a shutdown. The helper must not hold any lock while sleeping.

## 6. Taking both dongles, or none

**Entering the queues.** When the coder wants to compile, it pushes one entry into each of its two dongles’ heaps. The key is:

- **fifo:** an arrival value assigned **once per request**, the same in both queues. A shared counter or timestamp works. Equal keys are broken by `coder_id`.
- **edf:** `compile_start + time_to_burnout`. It doesn’t change while waiting, so it’s consistent in both queues.

**The check (repeated in a loop).** The coder locks both dongle mutexes in index order and verifies all of these:

1. The stop flag is not set.
2. It is at the front of **both** heaps.
3. Both dongles are not owned.
4. Both dongles’ cooldown has passed (`now >= use_from`).

If everything passes, the coder pops itself from both heaps, marks both dongles owned, unlocks, and proceeds to compile. If anything fails, it takes nothing, unlocks, and waits (see section 8).

**Why this is deadlock-free.** The coder with the globally lowest key is at the front of both its queues. Once those dongles are free and past cooldown, it can always go. Coders in debug or refactor aren’t in any queue, so they block nobody. Nobody holds a dongle while idle.

**Why lock order still matters.** Taking both mutexes at once to inspect state could itself deadlock if two coders lock them in opposite orders. Always locking the lower index first prevents that. This is separate from the “take both” logic, which is about ownership.

## 7. Releasing dongles

After compiling, for each of the two dongles (lowest index first):

1. Lock it.
2. Clear the owner.
3. Set `use_from = now + dongle_cooldown`.
4. Signal or broadcast its condition variable so waiting neighbors recheck.
5. Unlock.

The releasing coder **never waits out the cooldown**. It moves on to debugging immediately. The waiter handles the cooldown.

## 8. Waiting (decision still open)

`pthread_cond_wait` releases only one mutex, but a coder needs to wake when *either* dongle changes. Options:

- **A.** Sleep on one dongle’s condition variable using `pthread_cond_timedwait` with a short timeout (a few ms at most), then recheck everything. Simple, partly polling.
- **B.** Give each coder its own condition variable, and have releasing coders signal their neighbors.
- **C.** One table-wide lock and condition variable. Simplest to get right, but check whether it conflicts with the “each dongle has its own mutex” requirement.

Since you need timed waits for the cooldown regardless, option A uses that same mechanism for everything. It works like this:

- Lock both dongle mutexes in index order and check the conditions.
- If the check fails, unlock the other dongle and wait on one dongle's condition variable with a short timeout (about 1 ms, or earlier if the only blocker is a cooldown ending at use_from).
- After waking, for any reason, relock both and recheck from the top.

If the dongle you didn't sleep on changes, you may not be woken immediately, but the timeout bounds the delay to about a millisecond. That fits inside your 10 ms burnout precision. You keep your current mutex rules unchanged, and the lost-wakeup problem can't hang you, because the timeout always brings you back.

Whichever is picked, these rules hold:

- **Always recheck the conditions in a loop** after waking, because of spurious wakeups and because you might not be first in line.
- If the only blocker is the cooldown, the timeout can be set to `use_from` of the blocking dongle.
- Never wait without a way to be woken on stop. If you wait with no timeout, the monitor’s broadcast must reach you.

## 9. The monitor

A loop that runs roughly every 1 ms:

1. For each coder: lock `coder.lock`, read `compile_start` and `compile_count`, unlock.
2. **Burnout:** if `now - compile_start >= time_to_burnout` for any coder:
   - set `stop_sim` (under `sim.lock`),
   - print “burned out” for that coder (the print function needs a special case so this message is allowed even though the stop flag is set),
   - wake everyone (see below).
3. **Success:** if every coder has `compile_count >= number_of_compiles_required`: set `stop_sim`, wake everyone, print nothing special.

**Waking sleepers.** To avoid the lost-wakeup race (a coder checks the flag, then the monitor sets it and broadcasts, then the coder goes to sleep forever), the monitor should lock each dongle’s mutex around its broadcast. A coder that checks the flag and sleeps while holding the dongle mutex can’t be in that gap.

## 10. Logging

One print function that:

1. locks `print_lock`,
2. checks the stop flag (skip printing if the simulation is stopped, except for the burnout message),
3. prints `timestamp coder_id message`, where `timestamp = now - sim_start`,
4. unlocks.

Formats are exactly: `has taken a dongle`, `is compiling`, `is debugging`, `is refactoring`, `burned out`. For one coder’s compile, two “has taken a dongle” lines appear **after** both dongles are secured, then “is compiling”.

## 11. Argument validation

All eight arguments are mandatory. Reject:

- wrong argument count,
- non-digits, negatives, empty strings, and overflow (so `atoi` alone isn’t enough, write a strict checker first),
- zero where it makes no sense (for example, zero coders),
- a scheduler that isn’t exactly `fifo` or `edf`.

Print an error to stderr and return without creating threads.

## 12. Special cases

- **One coder:** one dongle exists, and left and right are the same one. Never lock its mutex twice. The coder can take the dongle (log it once) but can never compile, so it waits until the monitor declares burnout at `time_to_burnout`.
- **Two coders:** they share both dongles, so both queues contain both coders. Make sure your lock ordering still works.
- **Ties** in key: always broken by the lower `coder_id`.

## 13. Shutdown

1. The stop flag is set and everyone is woken. Coders notice it in their loop, in the sleep helper, or when waking from a wait, and return.
2. `main` joins all coder threads and the monitor.
3. Destroy every dongle mutex and condition variable, `print_lock`, `sim.lock`, and every coder lock.
4. Free the arrays.

Free only after joining, so no thread is still using the memory.

## 14. Remaining to-do list

1. Fix the struct issues from section 2.
2. Write the time helper (milliseconds as `long`) and the sleep-in-slices helper.
3. Write the heap (push, pop, peek-front, size, compare with tie-break).
4. Choose the waiting mechanism (section 8).
5. Write validation, then startup and shutdown, then the coder loop, then the monitor.
6. Test: one coder, two coders, odd counts, tight timings, both schedulers, a run that must finish, and a run that must burn out. Then check for leaks and use a thread sanitizer (`-fsanitize=thread`) for races.

a

5. Then the core: the acquire function

This is the hardest piece, so don't start it until 1 to 4 exist. Build it in this order:

Compute the key (fifo or edf) and push into both heaps.
Write the check as its own function, "can I take both right now?", which assumes both locks are held.
Write the wait loop around it.
Write the release function.