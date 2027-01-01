# Codexion: progress notes

Working notes for continuing on another computer. Delete this file before submitting.

**To resume with Claude:** open this repo and say
"Read PROGRESS.md and continue from where we left off." Attach the subject PDF (v1.5) too, as it is not in the repo.

## Where we are

Next action: **step 5b, stop check in `precise_sleep`** (details below), then step 6.

| # | Step | Status |
|---|---|---|
| 1 | Makefile, `main`, argument errors | done, tested |
| 2 | `get_time_ms`, `precise_sleep` | done, accurate to 1 ms from 0 to 1000 ms |
| 3 | Structs, init, cleanup | done, tested (see below) |
| 4a | Heap structs and `comes_before` | done, tested |
| 4b | `heap_push`, `heap_pop` | done, tested with `HEAP_MAX` 2 and 50 |
| 5a | `is_stopped`, `set_stop`, `log_state` | done, tested with 20 threads |
| 5b | Stop check inside `precise_sleep` | **next** |
| 6 | Taking and releasing dongles | to do |
| 7 | Coder threads | to do |
| 8 | Monitor thread | to do |
| 9 | Stress tests, Norm, README | to do |

The project builds with `make`. The program currently parses, initialises, cleans up and exits without output.

### Step 5b: what to change

So that a sleeping coder wakes up early when the simulation stops:

1. Claude changes the prototype in `codexion.h` to `void precise_sleep(t_sim *sim, long duration_ms);`
2. I change the function in `srcs/time.c` to match, and add a second condition to the loop: keep napping while there is time left **and** the simulation is not stopped (`is_stopped`).

Change both together, or the project does not build. Test: still accurate, and a 10 s sleep ends almost at once after `set_stop`.

### What step 3 left in place

- `init.c`: `init_sim` allocates both arrays, initialises `log_mutex` and `state_mutex`, then calls `init_coders` and `init_dongles`.
- `cleanup.c`: `free_sim` only frees the arrays; `destroy_sim` destroys all mutexes and conds, then calls `free_sim`.
- In `main`: init failed -> `free_sim`; init worked -> `destroy_sim`. Never both.
- `start_time` and `last_compile_start` are not set yet; set them when the simulation starts (step 7).
- Tested with 1, 4 and 200 coders and with each `malloc` failing: no leaks. Helgrind clean.

### Heap notes

- `HEAP_MAX` is 2 because only a dongle's two neighbours can wait for it. The sink loop in `heap_pop` never runs at that size; it is there so the heap is correct for any size.
- Most urgent request: `queue.array[0]`. Key: ticket number for `fifo`, `last_compile_start + time_to_burnout` for `edf`.

### Lock order

Always dongles first, then `log_mutex`, then `state_mutex`. Never take `log_mutex` while holding `state_mutex`.

### Questions still to answer

- The monitor reads `last_compile_start` while the coder writes it. What goes wrong without `state_mutex`?
- If each coder takes the left dongle and then waits for the right, how does that deadlock?

### Concepts already covered

`gettimeofday` and `struct timeval`, why time passed is `now - start`, mutexes and race conditions, `.` vs `->`, when to use `&`, `%` for the circular table, `malloc`/`free` pairing, how the heap sorts by `key` and where the key comes from, `!`, why `stop` is copied to a local variable under the lock.

## How we work

- I am learning. I know OS theory (Neso Academy course) but am new to pthreads in practice.
- For each step: Claude explains the idea, I write the code, Claude reviews and tests it. Do not write whole solutions for me; I must be able to explain and modify the code at the evaluation.
- Claude handles the Makefile and adds function prototypes to `codexion.h`; I write the function bodies.
- Ignore formatting, 42 headers and norminette until step 9.

## Design decisions

**Taking dongles.** A coder joins the queues of both dongles at once, and takes both only when it is first in both queues and both dongles are free and cooled down.
- No deadlock: nobody holds one dongle while waiting for the other (breaks hold and wait).
- Progress: requests have one strict global order, so the highest-priority waiter is first in both its queues.

**Waiting.**
1. Lock both dongle mutexes, always lower index first.
2. If a dongle blocks us, unlock the other one and wait on the blocking dongle's `cond` (`pthread_cond_timedwait` if it is only cooling down).
3. After waking, relock both in order and check again.

Releasing a dongle broadcasts its `cond`. When stopping, set `stop`, then lock each dongle's mutex and broadcast so that sleeping coders wake up. Waiters check `stop` before each wait, while holding the dongle mutex.

**Queue priority.**
- `fifo`: a ticket number, taken while holding both dongle mutexes.
- `edf`: deadline = `last_compile_start + time_to_burnout`. Ties: odd IDs first, then lower ID.
- Even coders start slightly later. Otherwise 1 blocks 2, 2 blocks 3, and so on, and the first round runs one at a time.

**Dongle layout** (array index i from 0): left = `dongles[i]`, right = `dongles[(i + 1) % n]`. Neighbours must point to the same dongle, never to copies.

**One coder:** only one dongle exists. Take it, log it, wait, burn out.

**Compile count** goes up when a compile finishes.

**Logging.** Check `stop` and read the timestamp while holding `log_mutex`, so timestamps stay in order and nothing prints after a burnout.

**Later in step 5:** add a stop check to the `precise_sleep` loop so sleeping coders can exit early.

## Subject rules that are easy to forget

- Arguments: `number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler`
- Log messages: `has taken a dongle` (twice per compile), `is compiling`, `is debugging`, `is refactoring`, `burned out`. Format: `timestamp_in_ms X message`.
- Burnout is logged within 10 ms, by a separate monitor thread.
- The simulation stops on a burnout, or once every coder has compiled at least the required number of times (no message for this).
- No global variables, no libft, no leaks. The heap must be written by us.
- Allowed functions: `pthread_create`, `pthread_join`, `pthread_mutex_init/lock/unlock/destroy`, `pthread_cond_init/wait/timedwait/signal/broadcast/destroy`, `gettimeofday`, `clock_gettime`, `usleep`, `write`, `malloc`, `free`, `printf`, `fprintf`, `strcmp`, `strlen`, `atoi`, `memset`.

## Left for step 9

- `main.c`: change `return -1` to `return (1)`.
- Norm: tabs, 42 headers, function length (25 lines), 5 functions per file.
- Handle `malloc` and `pthread_create` failures cleanly (do this as we write steps 3 and 7; test it here).
- Test with ThreadSanitizer, Helgrind and Valgrind.
- `README.md` still uses the old names `n_coders`, `n_compiles`, `cooldown`. It also needs: the italic first line required by the subject, Description, Instructions, Resources (including how AI was used), Blocking cases handled, Thread synchronization mechanisms.
