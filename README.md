# *This project has been created as part of the 42 curriculum by rkadri.*

## Description

Codexion is a simulation built with threads and mutexes.

`N` coders sit around a table. There are `N` USB dongles between them. Each coder is a thread. A coder needs two dongles to compile: the one on their left and the one on their right. After compiling, they put both dongles back, then debug, then refactor, then start again.

A coder burns out if they do not start a new compile within `time_to_burnout` milliseconds. A monitor thread watches for this and stops the simulation. The simulation also stops when every coder has compiled enough times.

Each dongle has a mutex, a condition variable, and a small priority queue. The queue decides who gets the dongle next.

## Instructions

Compile:

```sh
make
```

Run:

```sh
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

All arguments are needed. Times are in milliseconds. `scheduler` is `fifo` or `edf`:

- `fifo`: the coder who asked first gets the dongle.
- `edf`: the coder closest to burning out gets the dongle. Its deadline is `last_compile_start + time_to_burnout`.

Examples:

```sh
./codexion 1 800 200 200 200 10 0 fifo     # only 1 dongle, cannot compile, burns out at ~800
./codexion 5 2000 200 200 200 10 0 fifo    # no burnout, stops after 10 compiles each
./codexion 5 2000 200 200 200 7 0 edf      # same, with edf
```

Makefile rules: `all`, `clean`, `fclean`, `re`.
Flags: `cc -Wall -Wextra -Werror -pthread`.

## Blocking cases handled

**Deadlock.** A deadlock needs the four Coffman conditions. Two of them are kept: only one coder can hold a dongle, and nobody can take a dongle from its owner. The other two are broken:

- *Hold and wait*: a coder asks for both dongles in one step, before waiting for either of them. If it gets the first one but the simulation stops, it gives it back.
- *Circular wait*: a coder never grabs a dongle directly. It gets one only when it is first in that dongle's queue. Both requests are added in one step, so the two queues agree with each other. A deadlock would need every coder to be in front of its neighbour on one dongle and behind it on the other. That is a loop inside a sorted order, so it cannot happen.

**Starvation.** Each request is sorted by `(priority, arrival number, coder id)`. With `fifo` the priority is the arrival number. With `edf` it is the burnout deadline. The last two fields make the order always clear, so a request is never skipped forever. With `edf`, the coder closest to burnout goes first.

**Cooldown.** When a dongle is released, it stores `now + dongle_cooldown`. The first coder in the queue sleeps with `pthread_cond_timedwait` until that time. It does not loop and waste CPU, and nobody can take the dongle earlier.

**One coder.** With one coder there is only one dongle. The coder takes it, prints one line, and waits. It can never compile, so the monitor makes it burn out.

**Burnout timing.** The monitor checks every 250 µs, which is much faster than the 10 ms limit. It takes the log mutex, sets the stop flag, then prints `burned out`. So this line is always the last one.

**Mixed logs.** Every message is printed while holding the log mutex. The two `has taken a dongle` lines and the `is compiling` line are printed together under one lock, so nothing can cut between them. Nothing is printed after the simulation stops.

## Thread synchronization mechanisms

There are no global variables. Each thread gets a pointer to its own `t_coder` or to the shared `t_simulation`.

| Primitive | Protects | Why |
| --- | --- | --- |
| `pthread_mutex_t dongle->lock` | `held`, `available_at`, the queue | one owner per dongle |
| `pthread_cond_t dongle->cond` | — | waiting coders sleep instead of looping |
| `pthread_mutex_t sim->enqueue` | the two requests | both are added in one step |
| `pthread_mutex_t sim->log` | `stdout` | one message at a time |
| `pthread_mutex_t sim->stop_lock` | `stopped` | used only by `sim_stopped()` and `sim_stop()` |
| `pthread_mutex_t coder->state` | `last_compile_start`, `compiles_count` | shared by a coder and the monitor |

**How races are avoided.** `coder->state` is the only place where a coder thread and the monitor thread meet. The coder writes `last_compile_start` before it compiles, and `compiles_count` after. The monitor reads both. They use the same mutex, and neither side ever touches these fields without it, so the monitor always reads a complete value. The same rule is used for `stopped` and for the dongle fields.

**How threads talk to each other.** Coders never talk directly. When a coder releases a dongle, it calls `pthread_cond_broadcast` on it, so waiting coders wake up. To stop everything, the monitor sets `stopped` and broadcasts on every dongle. Threads sleeping in `pthread_cond_wait` wake up, see the flag, and leave their loop. No thread is ever killed from outside. `precise_sleep()` also checks the flag while it sleeps, so a stop is seen in about one millisecond.

## Resources

- `man`  an interface to the system reference manuals.
- [Unix Threads in C](https://youtube.com/playlist?list=PLfqABt5AS4FmuQf70psXrsMLEDQXNkLq2&si=mwWF-HyGw58vp6KE).
- [Why Are Threads Needed On Single Core Processors](https://youtu.be/M9HHWFp84f0?si=BwUXC8N4AOv-DQBm).
- [Threads On Multicore Systems](https://youtu.be/5sw9XJokAqw?si=x8OsFl_yFc4yaqUV).

### AI usage

AI was used in the following ways during this project:

- **Explaining**: condition variables, EDF scheduling, ....
- **README drafting**: this README was drafted with AI assistance.
# Codexion
# Codexion
