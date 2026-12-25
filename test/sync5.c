#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <fcntl.h>
#include <sys/stat.h>

volatile int cnt = 0;
sem_t *sem;

void *thread(void *vargp) {
    int niters = *((int *)vargp);
    for (int i = 0; i < niters; i++) {
        sem_wait(sem);
        cnt++;
        sem_post(sem);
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

    sem_unlink("/prog_sem");
    sem = sem_open("/prog_sem", O_CREAT, 0644, 1);
    if (sem == SEM_FAILED) {
        perror("sem_open");
        return 1;
    }

    pthread_create(&tid1, NULL, thread, &niters);
    pthread_create(&tid2, NULL, thread, &niters);
    pthread_join(tid1, NULL);
    pthread_join(tid2, NULL);

    if (cnt != (2 * niters))
        printf("BOOM! cnt=%d\n", cnt);
    else
        printf("OK cnt=%d\n", cnt);

    sem_close(sem);
    sem_unlink("/prog_sem");
    return 0;
}


#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

volatile int cnt = 0;
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;

void *thread(void *vargp) {
    int niters = *((int *)vargp);
    for (int i = 0; i < niters; i++) {
        pthread_mutex_lock(&m);
        cnt++;
        pthread_mutex_unlock(&m);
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

    pthread_create(&tid1, NULL, thread, &niters);
    pthread_create(&tid2, NULL, thread, &niters);
    pthread_join(tid1, NULL);
    pthread_join(tid2, NULL);

    if (cnt != (2 * niters))
        printf("BOOM! cnt=%d\n", cnt);
    else
        printf("OK cnt=%d\n", cnt);

    pthread_mutex_destroy(&m);
    return 0;
}


#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdbool.h>

volatile int cnt = 0;
atomic_flag lock = ATOMIC_FLAG_INIT;

void spin_lock(atomic_flag *l) {
    while (atomic_flag_test_and_set(l));
}

void spin_unlock(atomic_flag *l) {
    atomic_flag_clear(l);
}

void *thread(void *vargp) {
    int niters = *((int *)vargp);
    for (int i = 0; i < niters; i++) {
        spin_lock(&lock);
        cnt++;
        spin_unlock(&lock);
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

    pthread_create(&tid1, NULL, thread, &niters);
    pthread_create(&tid2, NULL, thread, &niters);
    pthread_join(tid1, NULL);
    pthread_join(tid2, NULL);

    if (cnt != (2 * niters))
        printf("BOOM! cnt=%d\n", cnt);
    else
        printf("OK cnt=%d\n", cnt);

    return 0;
}


