*This project has been created as part of the 42 curriculum by \<sgroenve>.*

# Codexion

## Description

Codexion is a concurrency simulation written in C with POSIX threads, mutexes
and condition variables.

Several coders sit in a circle around a shared Quantum Compiler. Between every
two neighbouring coders lies one USB dongle (as many dongles as coders). To
compile, a coder needs **two dongles at the same time**, the one to their left and right. After compiling, a coder puts both dongles back, debugs, refactors, and then tries to compile again. Three rules make it hard:

- **Burnout.** A coder who does not start a compile within `time_to_burnout`
  ms of their last compile start (or since the simulation started) burns out
  and the simulation ends.
- **Cooldown.** A released dongle cannot be taken again for `dongle_cooldown` ms.
- **Arbitration.** When several coders want the same dongle, the scheduler
  decides who gets it: `fifo` (first request first) or `edf` (earliest
  deadline first, where the deadline is `last_compile_start + time_to_burnout`).

This project is based on the dining philosophers problem. The goal is to keep
every coder alive when the parameters allow it, to detect a burnout within
10 ms, and to stop cleanly (no deadlock, data race or leak) either when a
coder burns out or when every coder has compiled at least
`number_of_compiles_required` times.

### Overview of the implementation

- One thread per coder, plus one monitor thread that detects burnout and
  the end of the simulation.
- Every dongle has its own waiting line, implemented as a small priority queue
  (heap) ordered by a key: arrival ticket for `fifo`, burnout deadline for `edf`,
  with the coder number as tie-breaker.
- A coder only takes dongles when it can take both, in one step.
- All shared state lives in struct passed to the threads. There are no
  global variables.

| File | Role |
|---|---|
| `main.c` | argument parsing, setup, start, join, cleanup |
| `parse_args.c` | strict argument validation |
| `sim_data.c`, `dongle.c`, `coder.c` | initialisation of the shared data, dongles and coders |
| `heap.c` | the priority queue of a dongle |
| `arbiter.c`, `coder_utils.c` | acquiring dongles, scheduling keys, start stagger |
| `monitor.c` | burnout and completion detection |
| `threads.c` | thread creation and joining |
| `helpers.c` | time, stop flag, serialised logging, interruptible sleep |
| `clean_resources.c` | destroy mutexes and freeing memory |

## Instructions

### Compilation

```
make          # builds ./codexion with -Wall -Wextra -Werror -pthread
make clean    # removes object files
make fclean   # removes object files and the binary
make re       # fclean + all
```

### Execution

```
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

| Argument | Meaning | Accepted values |
|---|---|---|
| `number_of_coders` | coders and dongles | 1 to 200 |
| `time_to_burnout` | ms | integer > 0 |
| `time_to_compile` | ms, two dongles held | integer > 0 |
| `time_to_debug` | ms | integer >= 0 |
| `time_to_refactor` | ms | integer >= 0 |
| `number_of_compiles_required` | stop once every coder reached it | integer >= 0 (use at least 1) |
| `dongle_cooldown` | ms | integer >= 0 |
| `scheduler` | arbitration policy | exactly `fifo` or `edf` |

Only plain decimal digits are accepted (no sign, no decimals, no empty string)
and values must fit in an `int`. Anything else is rejected with a message on
`stderr` and exit status 1, before any thread is created.

Examples:

```
./codexion 1 800 200 200 200 10 0 fifo     # one dongle only: burns out at ~800 ms
./codexion 5 2000 200 200 200 10 0 fifo    # no burnout, stops after 10 compiles each
./codexion 5 3000 200 200 200 10 400 edf   # with a dongle cooldown
./codexion 5 500 200 200 200 10 0 fifo     # infeasible: burns out at ~500 ms
```

Output format (one line per state change, timestamps in ms since the start):

```
<timestamp> <coder> has taken a dongle
<timestamp> <coder> is compiling
<timestamp> <coder> is debugging
<timestamp> <coder> is refactoring
<timestamp> <coder> burned out
```

Every `is compiling` line is directly preceded by two `has taken a dongle`
lines of the same coder. After a burnout, nothing else is printed.

### Checking for races and leaks

```
valgrind --tool=helgrind ./codexion 5 3000 200 200 200 10 800 fifo
valgrind --tool=drd ./codexion 5 3000 200 200 200 10 800 fifo
cc -g -fsanitize=thread -pthread -I include src/*.c -o codexion_tsan
```

Helgrind runs the program much more slowly, so use generous timings with it.

## Resources

References:

- man pages
- Wikipedia (the dining philosophers problem)
- Stack overflow/geeksforgeeks (general questions)
- Valgrind manual: Helgrind and DRD
- A lot (a lot) more

### Use of AI

The use of AI was limited to the following tasks

- **Explanation of concepts:** Explaining the general use of the pthreads library with examples.
- **Planning:** Deciding on a general approach before any code was written, by debunking approaches I suggested.
- **Discussion:** Pointing out issues in theoratical approaches, without giving the solution.

## Blocking cases handled

**Deadlock.** The  deadlock (everyone holds one dongle and waits for the
other) needs a coder to hold one dongle while waiting for a second. This never
happens: a coder checks if both dongles are availaible and takes both in a single step under
the table lock, or takes nothing and waits. Waiting coders hold no dongle.

**Starvation.** Each dongle has a priority queue. Under `fifo` the key is a
ticket taken when the coder starts to wait. Under `edf` the key is the burnout
deadline (`last_compile_start + time_to_burnout`, with a bit that puts coders
who haven't compiled ahead on an equal deadline). Equal keys are broken by the
lowest coder number, so the order is fully deterministic. A coder only starts
when it is not *outranked* on either dongle, meaning: the first coder in that
dongle's queue who is already allowed to start is someone else, and that coder
can start right now (its other dongle is free and past its cooldown, and it is
also first in line there).

**Staggered start.** For an odd number of coders (3 or more) the first compiles
are spread out in half-slots of `time_to_compile + dongle_cooldown`, so each
coder gets a regular turn around the circle. The stagger is skipped when the
last coder would start later than 90% of `time_to_burnout`.

**Cooldown.** A released dongle sets `use_from = release time + cooldown` and
cannot be taken before that. No event happens when a cooldown ends, so waiting
coders wake up at least every millisecond to re-check.

**Burnout detection.** The monitor thread checks every coder about every
millisecond, reading `compile_start` and `compile_count` under the coder's own
mutex. It sets the stop flag first, then prints `burned out`, so no normal line
can follow it. A coder that already reached the required number of
compiles is never reported as burned out.

## Thread synchronization mechanisms

| Primitive | Protects / does | Used by |
|---|---|---|
| `pthread_create` / `pthread_join` | one thread per coder and one monitor thread, joined before cleanup | `threads.c` |
| `table_lock` (mutex) | the state of all dongles (`taken`, `use_from`), the priority queues, the decision to take dongles | coders (`arbiter.c`, `dongle.c`), monitor (on stop) |
| `table_cond` (condition variable) | coders wait here until dongles may have become available or the simulation stops | coders, `put_dongles`, monitor |
| `lock` (mutex) | the stop flag and the arrival ticket counter | all threads |
| `print_lock` (mutex) | serialises output | all threads |
| coder `lock` (one mutex per coder) | `compile_start` and `compile_count`, read by the monitor while the coder writes them | coder, monitor |

Why one table-wide mutex instead of one per dongle: to decide whether a coder
may start, the code must look at both of its dongles and at the queues of the
neighbouring coders' dongles, and then take both dongles, as one atomic step.
With one mutex per dongle this needs several locks held at once, in a fixed
order. A single lock makes the decision atomic by construction and removes the
lock-ordering problem for dongles. The cost is that coders contend on one lock,
which is acceptable for up to 200 coders and millisecond timings.

Race conditions are prevented by never accessing without holding the lock. If another thread then tries to take the same lock, it sleeps until the lock is released. This prevents race conditions	