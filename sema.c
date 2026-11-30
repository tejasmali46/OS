
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t parking;

void* car(void* arg) {
    int id = *(int*)arg;

    printf("Car %d is waiting for parking\n", id);

    sem_wait(&parking);

    printf("Car %d entered the parking area\n", id);

    sleep(2);

    printf("Car %d left the parking area\n", id);

    sem_post(&parking);

    return NULL;
}

int main() {
    pthread_t t[4];
    int id[4];

    sem_init(&parking, 0, 2);

    for (int i = 0; i < 4; i++) {
        id[i] = i + 1;
        pthread_create(&t[i], NULL, car, &id[i]);
    }

    for (int i = 0; i < 4; i++) {
        pthread_join(t[i], NULL);
    }

    sem_destroy(&parking);

    return 0;
}
