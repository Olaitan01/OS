# Mutex vs No-Mutex Demo

This workspace contains two small C programs demonstrating the difference
between incrementing a shared counter with and without a mutex.

Files
- [race.c](race.c): increments a shared counter from multiple threads without synchronization (race condition).
- [mutex.c](mutex.c): same as `race.c` but uses `pthread_mutex_t` to protect the counter.
- [Makefile](Makefile): build targets `race` and `mutex`.

Build
```
make
```

Run
```
./race <threads> <loops>
./mutex <threads> <loops>
```

Examples
- Build and run with 4 threads and 1000000 loops each:

```
make
./race 4 1000000
./mutex 4 1000000
```

`race` typically prints an Actual value less than Expected due to lost updates.
`mutex` should print Actual equal to Expected.
# OS