#define _DEFAULT_SOURCE
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define K 3
#define N 10

sem_t printers;
pthread_mutex_t mutex;

int active = 0;
int max_active = 0;

void* print_job(void* arg) {
    int id = *(int*)arg;

    sem_wait(&printers);

    pthread_mutex_lock(&mutex);

    active++;

    if (active > max_active)
        max_active = active;

    printf("Thread %d is printing. Active printers: %d\n",
           id, active);

    pthread_mutex_unlock(&mutex);

    usleep(200000);

    pthread_mutex_lock(&mutex);

    active--;

    printf("Thread %d finished. Active printers: %d\n",
           id, active);

    pthread_mutex_unlock(&mutex);

    sem_post(&printers);

    return NULL;
}

int main(void) {
    pthread_t threads[N];
    int ids[N];

    sem_init(&printers, 0, K);
    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < N; i++) {
        ids[i] = i + 1;

        pthread_create(&threads[i], NULL,
                       print_job, &ids[i]);
    }

    for (int i = 0; i < N; i++)
        pthread_join(threads[i], NULL);

    printf("\nAvailable printers: %d\n", K);
    printf("Maximum simultaneous jobs: %d\n", max_active);
    printf("Remaining active jobs: %d\n", active);

    sem_destroy(&printers);
    pthread_mutex_destroy(&mutex);

    return 0;
}
