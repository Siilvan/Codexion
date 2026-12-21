*This project has been created as part of the 42 curriculum by \<sgroenve>*

# Codexion

## Description

**Codexion** is a multithreaded C program based on the Dining Philosophers concurrency problem, with added coder phases, dongle cooldowns, deadlines and distribution policies.

The goal of the project is to coordinate `N` coder threads competing for shared dongles without global state, data races, deadlocks, memory leaks or starvation. Each coder needs two adjacent dongles (left and right) to compile. After compiling, debugging, and refactoring, they immediately try to acquire the dongles again. The simulation ends when either every coder reaches `number_of_compiles_required` compiles or a coder misses their burnout deadline (`last_compile_start + time_to_burnout`).

## Instructions

### Compilation

The project builds with a `Makefile` from the root which supports `all`, `clean`, `fclean` and `re`.
It compiles with `-Wall -Wextra -Werror -pthread`.

```bash
make # Builds the project
make clean # Removes object files
make fclean # Removes object files and the program file
make re # Rebuilds the project
```
### Execution
All 8 arguments are required:
```bash
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> <time_to_refactor> <number_of_compiles_required> <dongle_cooldown> <scheduler>
```

### Usage Examples
```Bash
./codexion 4 800 200 200 200 5 50 fifo
./codexion 5 1000 200 150 150 10 100 edf
./codexion 1 500 200 100 100 3 50 fifo
```

## Blocking cases handled
To prevent a deadlock from happening, a coder only ever takes both dongles at the same time when possible. And doesn't hold a dongle while waiting for another one.