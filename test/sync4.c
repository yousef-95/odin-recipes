#include <stdio.h>
#include <stdint.h>
#include <pthread.h>

char **ptr; /* Global (shared by all threads) */

void *thread(void *vargp) {
    int myid = (int)(intptr_t)vargp; /* Local automatic (private per thread) */
    static int cnt = 0;              /* Local static (shared by all threads) */

    printf("[%d]: %s (svar=%d)\n", myid, ptr[myid], ++cnt);
    return NULL;
}

int main(void) {
    pthread_t tid;
    char *msgs[2] = {
        "Hello from foo",
        "Hello from bar"
    };
    ptr = msgs;

    for (int i = 0; i < 2; i++)
        pthread_create(&tid, NULL, thread, (void *)(intptr_t)i);

    pthread_exit(NULL); /* Waits for peer threads before process exits */
}


#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

volatile int cnt = 0; /* global */

void *thread(void *vargp) {
    int niters = *((int *)vargp);
    for (int i = 0; i < niters; i++)
        cnt++;
    return NULL;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <niters>\n", argv[0]);
        return 1;
    }
    int niters = atoi(argv[1]);
    pthread_t tid1, tid2;

    pthread_create(&tid1, NULL, thread, &niters);
    pthread_create(&tid2, NULL, thread, &niters);
    pthread_join(tid1, NULL);
    pthread_join(tid2, NULL);

    if (cnt != (2 * niters))
        printf("BOOM! cnt=%d (expected %d)\n", cnt, 2 * niters);
    else
        printf("OK cnt=%d\n", cnt);

    return 0;
}


#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

volatile int cnt = 0;
sem_t mutex;

void *thread(void *vargp) {
    int niters = *((int *)vargp);
    for (int i = 0; i < niters; i++) {
        sem_wait(&mutex); /* P(s) */
        cnt++;
        sem_post(&mutex); /* V(s) */
    }
    return NULL;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <niters>\n", argv[0]);
        return 1;
    }
    int niters = atoi(argv[1]);
    pthread_t tid1, tid2;

    sem_init(&mutex, 0, 1); /* mutex = 1 */

    pthread_create(&tid1, NULL, thread, &niters);
    pthread_create(&tid2, NULL, thread, &niters);
    pthread_join(tid1, NULL);
    pthread_join(tid2, NULL);

    if (cnt != (2 * niters))
        printf("BOOM! cnt=%d\n", cnt);
    else
        printf("OK cnt=%d\n", cnt);

    sem_destroy(&mutex);
    return 0;
}