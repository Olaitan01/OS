/*
 * race.c
 * Demonstrates a race condition with multiple threads incrementing a
 * shared counter without synchronization.
 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int counter = 0;
int loops = 1000000;

void *worker(void *arg) {
    for (int i = 0; i < loops; ++i) {
        counter++; /* not protected: race condition */
    }
    return NULL;
}

int main(int argc, char **argv) {
    int threads = 4;
    if (argc > 1) threads = atoi(argv[1]);
    if (argc > 2) loops = atoi(argv[2]);

    pthread_t *t = malloc(sizeof(pthread_t) * threads);
    if (!t) {
        perror("malloc");
        return 1;
    }

    for (int i = 0; i < threads; ++i) pthread_create(&t[i], NULL, worker, NULL);
    for (int i = 0; i < threads; ++i) pthread_join(t[i], NULL);

    printf("Expected: %d\n", threads * loops);
    printf("Actual:   %d\n", counter);

    free(t);
    return 0;
}
