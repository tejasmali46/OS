
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t lock;
pthread_cond_t cond;

int completed = 0;

void* worker(void* arg) {
    int id = *(int*)arg;

    printf("Worker %d started\n", id);

    sleep(2);

    pthread_mutex_lock(&lock);

    completed++;

    printf("Worker %d completed\n", id);

    if (completed == 3) {
        pthread_cond_broadcast(&cond);
    }

    pthread_mutex_unlock(&lock);

    return NULL;
}

int main() {
    pthread_t t[3];
    int id[3];

    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&cond, NULL);

    for (int i = 0; i < 3; i++) {
        id[i] = i + 1;
        pthread_create(&t[i], NULL, worker, &id[i]);
    }

    pthread_mutex_lock(&lock);

    while (completed < 3) {
        pthread_cond_wait(&cond, &lock);
    }

    pthread_mutex_unlock(&lock);

    printf("\nAll workers completed!\n");

    for (int i = 0; i < 3; i++) {
        pthread_join(t[i], NULL);
    }

    pthread_cond_destroy(&cond);
    pthread_mutex_destroy(&lock);

    return 0;
}
