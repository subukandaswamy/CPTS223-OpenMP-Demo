# CPTS 223: OpenMP Demos

Demo programs shown in the Parallel Computing lectures of CPTS 223 (Advanced Data Structures in C++), Fall 2026, at Washington State University. They are run live in GitHub Codespaces during lecture. This repository is for those in-class demos only; it is not an assignment and nothing here is submitted.

## AI use

The code, the Makefile, the Codespaces configuration and this README in this repository were generated with Claude, an AI assistant made by Anthropic, at the instructor's direction.

## Running them in GitHub Codespaces

OpenMP needs a compiler that supports it. The Codespace for this repo has one ready (Ubuntu 24.04 with GCC 13), so nothing has to be installed on your own machine.

1. On this repo's page, click **Code**, open the **Codespaces** tab, and click **Create codespace on main**.
2. Wait for the terminal to finish setting up. The programs are built for you the first time.
3. In the terminal, run any program, for example `./02_hello_omp`.

To rebuild after editing a file, run `make`. To start fresh, run `make clean` and then `make`.

## Running them on your own Linux or WSL machine

```
sudo apt install g++ make
make
```

The Apple clang compiler on macOS does not support OpenMP out of the box, so use a Codespace there.

## The programs

| Program | What to look for |
| --- | --- |
| `01_hello_threads` | Four threads created and joined with `std::thread`. Run it a few times: the order changes, and lines can come out mixed up, because every thread writes to the same `std::cout`. |
| `02_hello_omp` | The same with one OpenMP pragma. The team size comes from the number of cores; try `OMP_NUM_THREADS=4 ./02_hello_omp` to change it without recompiling. |
| `03_parallel_for` | Sixteen loop iterations split among the team. Each thread gets one block of consecutive iterations. |
| `04_race` | Every thread adds 1 to the same counter. The total comes out short, and different on every run. |
| `05_fixed` | The same loop protected with `critical` and with `atomic`. Both totals are correct. |
| `07_schedule` | A loop where later iterations take longer. With `schedule(static)` the thread holding the last block works much longer than the others; with `schedule(dynamic, 1)` the work evens out. Run it with as many threads as cores, for example `OMP_NUM_THREADS=2 ./07_schedule` on a 2-core machine. |
| `08_speedup` | Estimates pi with 1, 2, 4 and 8 threads and prints the time, speedup and efficiency of each. Speedup stops growing once there are more threads than cores (`nproc`). |
| `09_word_freq` | Counts word frequencies in a long generated text with `unordered_map`: sequentially, with one shared map protected by `critical`, with one shared map protected by a lock, and with one map per thread merged at the end. The parallel versions run with 1, 2 and 4 threads, and the table shows the time and speedup of each. `./09_word_freq race` runs the version with no protection at all: the count comes out wrong, or the program crashes or gets stuck, and it stops itself after 5 seconds. |

## Setting the number of threads

```
OMP_NUM_THREADS=4 ./04_race
```

`OMP_NUM_THREADS` is an environment variable that OpenMP reads when the program starts. Written before the command like this, it applies to that one run only. `nproc` prints how many cores the machine has.

## Why `-O0`

The Makefile turns compiler optimization off for programs 01 to 05. With optimization on, the compiler can rewrite the loop in `04_race` so that each thread adds its whole share to the counter in one step, and the race becomes hard to see. Real programs are built with optimization on; the fix is still `critical`, `atomic`, or a reduction, never relying on the compiler.

Programs 07 to 09 measure time, so the Makefile builds them with optimization on (`-O2`). Timing unoptimized code says little about real programs.
