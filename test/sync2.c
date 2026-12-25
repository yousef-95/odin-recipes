#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define ROUNDS 5

int readcnt = 0;
int shared_data = 0;
sem_t mutex; /* Protects readcnt */
sem_t w;     /* Controls access to shared_data */

void *reader(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < ROUNDS; i++) {
        /* Register as a reader */
        sem_wait(&mutex);
        readcnt++;
        if (readcnt == 1)
            sem_wait(&w); /* First reader locks w */
        sem_post(&mutex);

        /* Reading happens here */
        printf("[Reader %d] read shared_data = %d (active readers: %d)\n",
               id, shared_data, readcnt);
        usleep(50000);

        /* Unregister as a reader */
        sem_wait(&mutex);
        readcnt--;
        if (readcnt == 0)
            sem_post(&w); /* Last reader releases w */
        sem_post(&mutex);

        usleep(50000);
    }
    return NULL;
}

void *writer(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < ROUNDS; i++) {
        sem_wait(&w); /* Exclusive access */
        shared_data += 10;
        printf("[Writer %d] updated shared_data to %d\n", id, shared_data);
        usleep(50000);
        sem_post(&w); /* Release access */

        usleep(80000);
    }
    return NULL;
}

int main(void) {
    pthread_t r[3], wr;
    int r_ids[3] = {1, 2, 3};
    int w_id = 1;

    sem_init(&mutex, 0, 1);
    sem_init(&w, 0, 1);

    for (int i = 0; i < 3; i++)
        pthread_create(&r[i], NULL, reader, &r_ids[i]);
    pthread_create(&wr, NULL, writer, &w_id);

    for (int i = 0; i < 3; i++)
        pthread_join(r[i], NULL);
    pthread_join(wr, NULL);

    sem_destroy(&mutex);
    sem_destroy(&w);
    return 0;
}