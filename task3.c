
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

#define BUFFER_SIZE 8
#define P 2
#define C 2
#define K 6

int buffer[BUFFER_SIZE];
int in_pos = 0;
int out_pos = 0;

sem_t empty_slots;
sem_t full_slots;
pthread_mutex_t buffer_mutex;

void *producer(void *arg) {
    int id = *(int *)arg;

    for (int i = 0; i < K; i++) {
        int item = (id - 1) * K + i + 1;

        sem_wait(&empty_slots);
        pthread_mutex_lock(&buffer_mutex);

        buffer[in_pos] = item;
        in_pos = (in_pos + 1) % BUFFER_SIZE;

        printf("Producer %d produced %d\n", id, item);

        pthread_mutex_unlock(&buffer_mutex);
        sem_post(&full_slots);
    }

    return NULL;
}

void *consumer(void *arg) {
    int id = *(int *)arg;

    for (int i = 0; i < P * K / C; i++) {
        sem_wait(&full_slots);
        pthread_mutex_lock(&buffer_mutex);

        int item = buffer[out_pos];
        out_pos = (out_pos + 1) % BUFFER_SIZE;

        printf("Consumer %d consumed %d\n", id, item);

        pthread_mutex_unlock(&buffer_mutex);
        sem_post(&empty_slots);
    }

    return NULL;
}

int main() {
    pthread_t producers[P], consumers[C];
    int producer_ids[P] = {1, 2};
    int consumer_ids[C] = {1, 2};

    sem_init(&empty_slots, 0, BUFFER_SIZE);
    sem_init(&full_slots, 0, 0);
    pthread_mutex_init(&buffer_mutex, NULL);

    for (int i = 0; i < P; i++)
        pthread_create(&producers[i], NULL, producer, &producer_ids[i]);

    for (int i = 0; i < C; i++)
        pthread_create(&consumers[i], NULL, consumer, &consumer_ids[i]);

    for (int i = 0; i < P; i++)
        pthread_join(producers[i], NULL);

    for (int i = 0; i < C; i++)
        pthread_join(consumers[i], NULL);

    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);
    pthread_mutex_destroy(&buffer_mutex);

    printf("All items produced and consumed\n");

    return 0;
}

