#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define N 5

char philosophers[N];
int forks[N];

pthread_mutex_t monitor;
pthread_cond_t row[N];

void printState() {
    printf("States: ");

    for (int i = 0; i < N; i++) {
        printf("%c ", philosophers[i]);
    }

    printf("\n");
    fflush(stdout);
}

void think(int n) {
    philosophers[n] = 'O';

    sleep(3);
}

void eat(int n) {

    pthread_mutex_lock(&monitor);

    philosophers[n] = 'o';

    while (forks[n] == 0 || forks[(n + 1) % N] == 0) {
        pthread_cond_wait(&row[n], &monitor);
    }

    forks[n] = 0;
    forks[(n + 1) % N] = 0;

    philosophers[n] = 'X';
    printState();

    pthread_mutex_unlock(&monitor);

    sleep(2);

    pthread_mutex_lock(&monitor);

    philosophers[n] = 'O';

    forks[n] = 1;
    forks[(n + 1) % N] = 1;

    pthread_cond_signal(&row[(n + 4) % N]);
    pthread_cond_signal(&row[(n + 1) % N]);

    pthread_mutex_unlock(&monitor);
}

void* philosopher(void* arg) {

    int n = *(int*)arg;

    while (1) {
        think(n);
        eat(n);
    }

    return NULL;
}

int main() {

    pthread_t dretve[N];
    int id[N];

    pthread_mutex_init(&monitor, NULL);

    for (int i = 0; i < N; i++) {
        forks[i] = 1;
        philosophers[i] = 'O';
        pthread_cond_init(&row[i], NULL);
    }

    printState();

    for (int i = 0; i < N; i++) {
        id[i] = i;
        pthread_create(&dretve[i], NULL, philosopher, &id[i]);
    }

    for (int i = 0; i < N; i++) {
        pthread_join(dretve[i], NULL);
    }

    pthread_mutex_destroy(&monitor);

    for (int i = 0; i < N; i++) {
        pthread_cond_destroy(&row[i]);
    }

    return 0;
}