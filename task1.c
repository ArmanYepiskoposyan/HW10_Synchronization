
#include <stdio.h>
#include <pthread.h>
#include <string.h>

#define N 4
#define M 1000000

long long counter = 0;

pthread_mutex_t mutex;
pthread_spinlock_t spinlock;

int mode;

void *increment(void *arg) {
    for (int i = 0; i < M; i++) {
        if (mode == 1)
            pthread_mutex_lock(&mutex);
        else if (mode == 2)
            pthread_spin_lock(&spinlock);

        counter++;

        if (mode == 1)
            pthread_mutex_unlock(&mutex);
        else if (mode == 2)
            pthread_spin_unlock(&spinlock);
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    pthread_t threads[N];

    if (argc != 2) {
        printf("Use: ./task1 none/mutex/spin\n");
        return 1;
    }

    if (strcmp(argv[1], "none") == 0)
        mode = 0;
    else if (strcmp(argv[1], "mutex") == 0)
        mode = 1;
    else if (strcmp(argv[1], "spin") == 0)
        mode = 2;
    else
        return 1;

    if (mode == 1)
        pthread_mutex_init(&mutex, NULL);
    else if (mode == 2)
        pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);

    for (int i = 0; i < N; i++)
        pthread_create(&threads[i], NULL, increment, NULL);

    for (int i = 0; i < N; i++)
        pthread_join(threads[i], NULL);

    printf("Expected value: %lld\n", (long long)N * M);
    printf("Actual value: %lld\n", counter);

    if (mode == 1)
        pthread_mutex_destroy(&mutex);
    else if (mode == 2)
        pthread_spin_destroy(&spinlock);

    return 0;
}

