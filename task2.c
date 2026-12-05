
#include <stdio.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define M 5000

long long balance = 0;

pthread_mutex_t mutex;
pthread_spinlock_t spinlock;

int use_spin;
int long_section;

void *transaction(void *arg) {
    int type = *(int *)arg;

    for (int i = 0; i < M; i++) {
        if (use_spin)
            pthread_spin_lock(&spinlock);
        else
            pthread_mutex_lock(&mutex);

        if (type == 1)
            balance++;
        else
            balance--;

        if (long_section)
            usleep(100);

        if (use_spin)
            pthread_spin_unlock(&spinlock);
        else
            pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    pthread_t threads[4];
    int types[4] = {1, 1, -1, -1};

    if (argc != 3) {
        printf("Use: ./task2 mutex/spin short/long\n");
        return 1;
    }

    if (strcmp(argv[1], "spin") == 0)
        use_spin = 1;
    else if (strcmp(argv[1], "mutex") == 0)
        use_spin = 0;
    else
        return 1;

    if (strcmp(argv[2], "long") == 0)
        long_section = 1;
    else if (strcmp(argv[2], "short") == 0)
        long_section = 0;
    else
        return 1;

    if (use_spin)
        pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);
    else
        pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < 4; i++)
        pthread_create(&threads[i], NULL, transaction, &types[i]);

    for (int i = 0; i < 4; i++)
        pthread_join(threads[i], NULL);

    printf("Final balance: %lld\n", balance);

    if (use_spin)
        pthread_spin_destroy(&spinlock);
    else
        pthread_mutex_destroy(&mutex);

    return 0;
}

