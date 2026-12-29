# codexion

Coders sit around a table with one USB dongle between each pair. A coder needs
both neighbouring dongles to compile, then debugs, refactors and starts again.
One that waits too long to compile burns out. Each coder is a thread, and the
[scheduler](#arguments) decides who gets a dongle next.

![Five coders taking turns with the dongles, beside a timeline of what each one does](preview.webp)

    git clone https://github.com/0xrreda/multithreading-scheduler.git
    cd multithreading-scheduler
    make
    ./codexion 5 900 200 200 200 7 50 edf

It needs `cc`, `make` and POSIX threads, and it prints a log. The animation
above is the first 2.4 seconds of that run, slowed down and drawn from the log.
A ring is the time a coder has left, and a red dongle is cooling down.

## Arguments

    ./codexion coders burnout compile debug refactor compiles cooldown scheduler

All eight are needed, and times are in milliseconds.

| Argument    | Meaning                                                | Least |
| ----------- | ------------------------------------------------------ | ----: |
| `coders`    | how many coders, and dongles                           |     1 |
| `burnout`   | longest time from one compile start to the next        |     1 |
| `compile`   | time spent compiling                                   |     1 |
| `debug`     | time spent debugging                                   |     0 |
| `refactor`  | time spent refactoring                                 |     0 |
| `compiles`  | stop once every coder has compiled this many times     |     1 |
| `cooldown`  | how long a dongle rests after it is put back           |     0 |
| `scheduler` | `fifo`: who asked first. `edf`: who burns out soonest |       |

The run also stops as soon as one coder burns out:

    ./codexion 1 800 200 200 200 10 0 fifo                # one dongle, never compiles
    ./codexion 4 310 200 100 100 10 0 fifo                # too tight, burns out
    ./codexion 5 2000 200 200 200 10 0 fifo               # everyone makes it

## Output

One line per event: the time, the coder and what happened.

    0 1 has taken a dongle
    0 1 has taken a dongle
    0 1 is compiling
    0 3 has taken a dongle
    0 3 has taken a dongle
    0 3 is compiling
    200 3 is debugging

Lines never mix, and `burned out` is always the last one.

## How it shares the dongles

Each dongle has a mutex, a condition variable and a queue for its two
neighbours. A coder joins both queues in one step, then takes the dongles one at
a time. It gets a dongle when it is first in the queue, the dongle is free and
the cooldown is over. Until then it sleeps instead of spinning.

With `fifo`, both queues agree on who came first, so coders can't end up waiting
for each other in a circle. A monitor thread looks for a burnout every 250 µs.

There are no global variables. These are the locks:

| Lock          | Protects                                        |
| ------------- | ----------------------------------------------- |
| `dongle.lock` | who holds the dongle, its cooldown and queue    |
| `coder.state` | last compile start and count, read by the monitor |
| `enqueue`     | joining both queues in one step                 |
| `log`         | one message at a time                           |
| `stop_lock`   | the flag that ends the run                      |

## Changing things

- `coder.c`, `coder_utils.c`: what a coder does
- `dongle.c`, `dongle_utils.c`: taking and putting back dongles
- `heap.c`, `heap_utils.c`: the queues
- `monitor.c`: burnout and the end of the run
- `sim.c`, `state.c`: setup, cleanup, logging
- `main.c`, `parser.c`, `utils.c`: arguments and time

`make` builds it, and `make re` builds it again from scratch. `make clean`
removes the object files, `make fclean` the program too.

## Credits

- [Unix threads in C](https://youtube.com/playlist?list=PLfqABt5AS4FmuQf70psXrsMLEDQXNkLq2),
  [why threads on one core](https://youtu.be/M9HHWFp84f0) and
  [threads on many cores](https://youtu.be/5sw9XJokAqw), and `man`.
- AI helped explain condition variables and EDF scheduling, and write this
  README.
- Built at 1337, for the 42 curriculum.
