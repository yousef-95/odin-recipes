#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NITERS 10

struct {
    int buf;      /* Single-element buffer */
    sem_t empty;  /* Available empty slots */
    sem_t full;   /* Available items */
} shared;

void *producer(void *arg) {
    (void)arg;
    for (int i = 0; i < NITERS; i++) {
        int item = i;
        printf("Produced %d\n", item);

        sem_wait(&shared.empty);
        shared.buf = item;
        sem_post(&shared.full);
    }
    return NULL;
}

void *consumer(void *arg) {
    (void)arg;
    for (int i = 0; i < NITERS; i++) {
        sem_wait(&shared.full);
        int item = shared.buf;
        sem_post(&shared.empty);

        printf("Consumed %d\n", item);
    }
    return NULL;
}

int main(void) {
    pthread_t tid_producer, tid_consumer;

    sem_init(&shared.empty, 0, 1);
    sem_init(&shared.full, 0, 0);

    pthread_create(&tid_producer, NULL, producer, NULL);
    pthread_create(&tid_consumer, NULL, consumer, NULL);

    pthread_join(tid_producer, NULL);
    pthread_join(tid_consumer, NULL);

    sem_destroy(&shared.empty);
    sem_destroy(&shared.full);
    return 0;
}


#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define BUF_SIZE 4
#define ITEMS_PER_THREAD 5

typedef struct {
    int *buf;     /* Buffer array */
    int n;        /* Maximum number of slots */
    int front;    /* Index of next item to remove */
    int rear;     /* Index of next available slot */
    sem_t mutex;  /* Protects shared buffer */
    sem_t slots;  /* Counts available slots */
    sem_t items;  /* Counts available items */
} sbuf_t;

sbuf_t sbuf;

void sbuf_init(sbuf_t *sp, int n) {
    if (n <= 0) exit(EXIT_FAILURE);
    sp->buf = calloc((size_t)n, sizeof(int));
    if (sp->buf == NULL) {
        perror("calloc");
        exit(EXIT_FAILURE);
    }
    sp->n = n;
    sp->front = sp->rear = 0;
    sem_init(&sp->mutex, 0, 1);
    sem_init(&sp->slots, 0, (unsigned int)n);
    sem_init(&sp->items, 0, 0);
}

void sbuf_deinit(sbuf_t *sp) {
    sem_destroy(&sp->mutex);
    sem_destroy(&sp->slots);
    sem_destroy(&sp->items);
    free(sp->buf);
}

void sbuf_insert(sbuf_t *sp, int item) {
    sem_wait(&sp->slots);
    sem_wait(&sp->mutex);
    sp->buf[sp->rear] = item;
    sp->rear = (sp->rear + 1) % sp->n;
    sem_post(&sp->mutex);
    sem_post(&sp->items);
}

int sbuf_remove(sbuf_t *sp) {
    int item;
    sem_wait(&sp->items);
    sem_wait(&sp->mutex);
    item = sp->buf[sp->front];
    sp->front = (sp->front + 1) % sp->n;
    sem_post(&sp->mutex);
    sem_post(&sp->slots);
    return item;
}

void *producer(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < ITEMS_PER_THREAD; i++) {
        int item = id * 100 + i;
        sbuf_insert(&sbuf, item);
        printf("[Producer %d] inserted %d\n", id, item);
    }
    return NULL;
}

void *consumer(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < ITEMS_PER_THREAD; i++) {
        int item = sbuf_remove(&sbuf);
        printf("[Consumer %d] removed %d\n", id, item);
    }
    return NULL;
}

int main(void) {
    pthread_t prod[2], cons[2];
    int ids[2] = {1, 2};

    sbuf_init(&sbuf, BUF_SIZE);

    for (int i = 0; i < 2; i++) {
        pthread_create(&prod[i], NULL, producer, &ids[i]);
        pthread_create(&cons[i], NULL, consumer, &ids[i]);
    }
    for (int i = 0; i < 2; i++) {
        pthread_join(prod[i], NULL);
        pthread_join(cons[i], NULL);
    }

    sbuf_deinit(&sbuf);
    return 0;
}