# Codexion: progress notes

Working notes for continuing on another computer. Delete this file before submitting.

**To resume with Claude:** open this repo and say
"Read PROGRESS.md and continue from where we left off." Attach the subject PDF (v1.5) too, as it is not in the repo.

## Where we are

Next action: **write `struct s_sim` in `includes/codexion.h`** (end of step 3a).

| # | Step | Status |
|---|---|---|
| 1 | Makefile, `main`, argument errors | done, tested |
| 2 | `get_time_ms`, `precise_sleep` | done, accurate to 1 ms from 0 to 1000 ms |
| 3a | Structs | `t_dongle` and `t_coder` done, `t_sim` missing |
| 3b | Init: allocate and connect everything | to do |
| 3c | Cleanup: destroy mutexes/conds, free | to do |
| 4 | Heap with FIFO/EDF comparison | to do |
| 5 | Logging and stop flag | to do |
| 6 | Taking and releasing dongles | to do |
| 7 | Coder threads | to do |
| 8 | Monitor thread | to do |
| 9 | Stress tests, Norm, README | to do |

The project builds with `make`. `main.c` currently just prints the parsed values; those prints are temporary.

### `t_sim` fields to write

`typedef struct s_sim t_sim;` is already in the header, so define it after `t_coder` as `struct s_sim { ... };` with no second `typedef`.

| Field | What it is |
|---|---|
| `params` | the parsed arguments (`t_params`) |
| `start_time` | when the simulation began, in ms |
| `stop` | 0 while running, 1 when it should end |
| `coders` | pointer to the array of coders |
| `dongles` | pointer to the array of dongles |
| `log_mutex` | keeps log lines from mixing |
| `state_mutex` | protects `stop`, `last_compile_start`, `compile_count` |

Open questions to answer:
- Why can `params` be a plain `t_params` while `coders` must be a pointer?
- The monitor reads `last_compile_start` while the coder writes it. What goes wrong without `state_mutex`?
- If each coder takes the left dongle and then waits for the right, how does that deadlock?

## How we work

- I am learning. I know OS theory (Neso Academy course) but am new to pthreads in practice.
- For each step: Claude explains the idea, I write the code, Claude reviews and tests it. Do not write whole solutions for me; I must be able to explain and modify the code at the evaluation.
- Claude may write repetitive parts such as the Makefile.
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

- `main.c`: change `return -1` to `return (1)` and remove the temporary prints.
- Norm: tabs, 42 headers, function length (25 lines), 5 functions per file.
- Handle `malloc` and `pthread_create` failures cleanly (do this as we write steps 3 and 7; test it here).
- Test with ThreadSanitizer, Helgrind and Valgrind.
- `README.md` still uses the old names `n_coders`, `n_compiles`, `cooldown`. It also needs: the italic first line required by the subject, Description, Instructions, Resources (including how AI was used), Blocking cases handled, Thread synchronization mechanisms.
