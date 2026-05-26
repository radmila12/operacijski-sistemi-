#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

int seatCount;
int visitorCount;

sem_t mutex;
sem_t boardSem;
sem_t rideSem;
sem_t unboardSem;
sem_t allUnboarded;

int boardCount = 0;
int unboardCount = 0;

void* visitor(void* arg) {
    int id = (int)(intptr_t)arg;

    while (1) {

        sem_wait(&boardSem);

        sem_wait(&mutex);
        boardCount++;
        printf("Visitor %d sits (%d/%d)\n", id + 1, boardCount, seatCount);

        if (boardCount == seatCount) {
            sem_post(&rideSem);
        }
        sem_post(&mutex);

        sem_wait(&unboardSem);

        sem_wait(&mutex);
        unboardCount++;

        printf("Visitor %d gets off (%d/%d)\n", id + 1, unboardCount, seatCount);

        if (unboardCount == seatCount) {
            sem_post(&allUnboarded);
        }
        sem_post(&mutex);
    }
    return NULL;
}

void* carousel(void* arg) {

    while (1) {

        printf("\nOpened!\n");

        for (int i = 0; i < seatCount; i++) {
            sem_post(&boardSem);
        }

        sem_wait(&rideSem);

        printf("Ride starts!\n");
        sleep(3);
        printf("Ride stops!\n");

        for (int i = 0; i < seatCount; i++) {
            sem_post(&unboardSem);
        }

        sem_wait(&allUnboarded);

        sem_wait(&mutex);
        boardCount = 0;
        unboardCount = 0;
        sem_post(&mutex);

        printf("Cycle ends!\n\n");
    }

    return NULL;
}

int main(int argCount, char *argValues[]) {
    if (argCount != 3)
    {
        printf("Use 2 arguments: seat count and visitor count.\n");
        return 1;
    }

    seatCount = atoi(argValues[1]);
    visitorCount = atoi(argValues[2]);

    pthread_t carouselThread, v[visitorCount];

    sem_init(&mutex, 0, 1);
    sem_init(&boardSem, 0, 0);
    sem_init(&rideSem, 0, 0);
    sem_init(&unboardSem, 0, 0);
    sem_init(&allUnboarded, 0, 0);

    pthread_create(&carouselThread, NULL, carousel, NULL);

    for (int i = 0; i < visitorCount; i++) {
        pthread_create(&v[i], NULL, visitor, (void*)(intptr_t)i);
    }

    pthread_join(carouselThread, NULL);

    return 0;
}