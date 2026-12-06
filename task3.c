#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

#define BUFFER_SIZE 8
#define P 2
#define C 2
#define K 10

int buffer[BUFFER_SIZE];

int in_pos = 0;
int out_pos = 0;

int produced = 0;
int consumed = 0;

sem_t empty_slots;
sem_t full_slots;

pthread_mutex_t buffer_mutex;

void* producer(void* arg) {
    int id = *(int*)arg;

    for (int i = 0; i < K; i++) {
        int item = id * K + i + 1;

        sem_wait(&empty_slots);
        pthread_mutex_lock(&buffer_mutex);

        buffer[in_pos] = item;
        in_pos = (in_pos + 1) % BUFFER_SIZE;
        produced++;

        printf("Producer %d produced %d\n", id, item);

        pthread_mutex_unlock(&buffer_mutex);
        sem_post(&full_slots);
    }

    return NULL;
}

void* consumer(void* arg) {
    int id = *(int*)arg;

    for (int i = 0; i < P * K / C; i++) {
        sem_wait(&full_slots);
        pthread_mutex_lock(&buffer_mutex);

        int item = buffer[out_pos];
        out_pos = (out_pos + 1) % BUFFER_SIZE;
        consumed++;

        printf("Consumer %d consumed %d\n", id, item);

        pthread_mutex_unlock(&buffer_mutex);
        sem_post(&empty_slots);
    }

    return NULL;
}

int main(void) {
    pthread_t producers[P];
    pthread_t consumers[C];

    int producer_ids[P];
    int consumer_ids[C];

    sem_init(&empty_slots, 0, BUFFER_SIZE);
    sem_init(&full_slots, 0, 0);

    pthread_mutex_init(&buffer_mutex, NULL);

    for (int i = 0; i < P; i++) {
        producer_ids[i] = i;

        pthread_create(&producers[i], NULL,
                       producer, &producer_ids[i]);
    }

    for (int i = 0; i < C; i++) {
        consumer_ids[i] = i;

        pthread_create(&consumers[i], NULL,
                       consumer, &consumer_ids[i]);
    }

    for (int i = 0; i < P; i++)
        pthread_join(producers[i], NULL);

    for (int i = 0; i < C; i++)
        pthread_join(consumers[i], NULL);

    printf("\nTotal produced: %d\n", produced);
    printf("Total consumed: %d\n", consumed);
    printf("Remaining items: %d\n", produced - consumed);

    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);

    pthread_mutex_destroy(&buffer_mutex);

    return 0;
}
