#define _GNU_SOURCE
#include <stdio.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define N 8
#define M 10000

long long balance = 0;

pthread_mutex_t mutex;
pthread_spinlock_t spinlock;

int use_spin = 0;
int long_cs = 0;

void* transaction(void* arg) {
    int amount = *(int*)arg;

    for (int i = 0; i < M; i++) {
        if (use_spin)
            pthread_spin_lock(&spinlock);
        else
            pthread_mutex_lock(&mutex);

        if (amount == 1)
            balance++;
        else
            balance--;

        if (long_cs)
            usleep(100);

        if (use_spin)
            pthread_spin_unlock(&spinlock);
        else
            pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main(int argc, char* argv[]) {
    if (argc != 3 ||
        (strcmp(argv[1], "mutex") != 0 &&
         strcmp(argv[1], "spin") != 0) ||
        (strcmp(argv[2], "short") != 0 &&
         strcmp(argv[2], "long") != 0)) {

        printf("Usage: %s mutex|spin short|long\n", argv[0]);
        return 1;
    }

    use_spin = strcmp(argv[1], "spin") == 0;
    long_cs = strcmp(argv[2], "long") == 0;

    pthread_t threads[N];

    int deposit = 1;
    int withdraw = -1;

    pthread_mutex_init(&mutex, NULL);
    pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);

    for (int i = 0; i < N; i++) {
        if (i % 2 == 0)
            pthread_create(&threads[i], NULL,
                           transaction, &deposit);
        else
            pthread_create(&threads[i], NULL,
                           transaction, &withdraw);
    }

    for (int i = 0; i < N; i++)
        pthread_join(threads[i], NULL);

    printf("Lock type: %s\n", argv[1]);
    printf("Critical section: %s\n", argv[2]);
    printf("Expected balance: 0\n");
    printf("Final balance: %lld\n", balance);

    pthread_mutex_destroy(&mutex);
    pthread_spin_destroy(&spinlock);

    return 0;
}
