#define _GNU_SOURCE
#include <stdio.h>
#include <pthread.h>

#define N 4
#define M 1000000

long long counter = 0;

pthread_mutex_t mutex;
pthread_spinlock_t spinlock;

int mode;

void* increment(void* arg) {
    for (int i = 0; i < M; i++) {
        if (mode == 0) {
            counter++;
        }
        else if (mode == 1) {
            pthread_mutex_lock(&mutex);
            counter++;
            pthread_mutex_unlock(&mutex);
        }
        else {
            pthread_spin_lock(&spinlock);
            counter++;
            pthread_spin_unlock(&spinlock);
        }
    }

    return NULL;
}

int main(void) {
    pthread_t threads[N];

    pthread_mutex_init(&mutex, NULL);
    pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);

    for (mode = 0; mode < 3; mode++) {
        counter = 0;

        if (mode == 0)
            printf("\nNo synchronization:\n");
        else if (mode == 1)
            printf("\nMutex:\n");
        else
            printf("\nSpinlock:\n");

        for (int i = 0; i < N; i++)
            pthread_create(&threads[i], NULL, increment, NULL);

        for (int i = 0; i < N; i++)
            pthread_join(threads[i], NULL);

        printf("Expected counter: %lld\n", (long long)N * M);
        printf("Actual counter:   %lld\n", counter);
    }

    pthread_mutex_destroy(&mutex);
    pthread_spin_destroy(&spinlock);

    return 0;
}
