*This project has been created as part of the 42 curriculum by fernfern.*

# Codexion

## Description
**Codexion** is a multithreaded concurrency simulation in C based on the classic Dining Philosophers problem. Multiple coders share limited USB dongles arranged in a circular topology and must acquire two adjacent dongles to compile code before running out of time (`time_to_burnout`).

Key technical features:
- **Thread synchronization:** POSIX threads (`pthread`), mutexes, and condition variables (`pthread_cond_timedwait`) to handle dongle cooldowns without busy-waiting.
- **Custom priority scheduling:** Per-dongle Min-Heap supporting **FIFO** (First-In, First-Out) and **EDF** (Earliest Deadline First) arbitration policies.
- **Deadlock & race prevention:** Asymmetric resource acquisition order, mutex-protected state, and a dedicated monitor thread for burnout and completion detection.

## Instructions

### Compilation
Navigate to the `coders/` directory and compile using `make`:
~~~bash
cd coders
make
~~~

### Execution
~~~bash
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> <time_to_refactor> <number_of_compiles_required> <dongle_cooldown> <scheduler>
~~~
- `scheduler`: `fifo` or `edf`

**Example:**
~~~bash
./codexion 4 800 200 200 100 5 50 edf
~~~

## Resources
- POSIX Threads Programming (`man pthreads`, `pthread_mutex_lock`, `pthread_cond_timedwait`).
- Edsger W. Dijkstra — *Hierarchical ordering of sequential processes* (Dining Philosophers resource hierarchy).
- AI assistance was used during development for architectural planning, debugging concurrency edge cases, and reviewing code compliance.
