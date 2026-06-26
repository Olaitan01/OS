/*
 * mutex.c
 * Demonstrates correct synchronization using a pthread mutex to protect
 * increments of a shared counter.
 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int counter = 0;
int loops = 1000000;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *worker(void *arg) {
    for (int i = 0; i < loops; ++i) {
        pthread_mutex_lock(&lock);
        counter++;
        pthread_mutex_unlock(&lock);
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
    pthread_mutex_destroy(&lock);
    return 0;
}
