# Multi-process perceptron in C (Unix IPC)

Unix course mini-project, IESE4 at Polytech Grenoble (2026), by Ameni Zeramdini and Karim Glelah.

A multilayer perceptron identifies the species of 150 Iris flowers (Setosa, Versicolor, Virginica) from 4 measurements: sepal and petal length and width. The network is deliberately split into several Unix processes that talk to each other through pipes, shared memory, a semaphore and a signal. The goal is to practice system programming, not speed: a single process would be enough for this computation.

Result: **148 of 150 flowers classified correctly (98.7 %)**.

## The network

- 4 inputs, normalized using the mean and standard deviation of each measurement
- layer 1: 3 neurons, `tanh` activation
- layer 2: 3 neurons, `softmax` activation, one output per species
- the weights and biases are given by the assignment; there is no training step

## The 5 processes

```
Monitor ──SIGUSR1──► Reader ──4 pipes (1 per input)──► Layer 1
   ▲                    │                                 │  shared memory
   │                    │                                 │  + semaphore
   │                    │                                 ▼
   │                    │                              Layer 2
   │                    │                                 │  3 pipes
   │                    │                                 ▼
   │                    └──── pipe (expected class) ──► Analyzer
   │                                                      │
   └─────────────── pipe (correct answers / total) ───────┘
```

| Process | Role |
|---|---|
| Reader (`lecteur`) | waits for `SIGUSR1`, reads `data_Iris.csv`, normalizes the data and sends each measurement down its own pipe |
| Layer 1 (`couche1`) | computes the 3 `tanh` outputs, stores them in shared memory and does `V` on the semaphore |
| Layer 2 (`couche2`) | does `P` on the semaphore, reads shared memory, computes the `softmax` and writes the 3 outputs to pipes |
| Analyzer (`analyseur`) | compares the predicted species with the expected one and counts the correct answers |
| Monitor (`moniteur`, the parent) | creates the IPC objects, forks the children, sends `SIGUSR1` to the reader and prints the final score |

Each process closes the pipe ends it doesn't use, which lets the readers detect the end of the data. The parent then removes the shared memory segment and the semaphore.

## Files

| File | Content |
|---|---|
| `main.c` | creates the pipes, the semaphore and the shared memory, then the 4 `fork`s |
| `processus.c/h` | the code of each process and the blocking of `SIGUSR1` (`sigprocmask` / `sigsuspend`) |
| `perceptron.c/h` | both layers, `tanh`, `softmax`, predicted class |
| `donnee.c/h` | CSV reading and normalization |
| `ipc.c/h` | helper functions for System V semaphores and shared memory |
| `data_Iris.csv` | the 150 flowers: 4 measurements and the species (0, 1 or 2) |

Source comments are in French.

## Build and run

On Linux (System V IPC isn't available on Windows; use WSL if needed):

```bash
make
./perceptron
```

The last line printed gives the score:

```
Moniteur : classification correcte 148/150 (98.7 %)
```

`make clean` removes the build files.
