#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <semaphore.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define LISTENQ 1024
#define MAXLINE 1024
#define NTHREADS 4
#define SBUFSIZE 16

typedef struct {
    int *buf;
    int n;
    int front;
    int rear;
    sem_t mutex;
    sem_t slots;
    sem_t items;
} sbuf_t;

sbuf_t sbuf;

void sbuf_init(sbuf_t *sp, int n) {
    sp->buf = calloc((size_t)n, sizeof(int));
    sp->n = n;
    sp->front = sp->rear = 0;
    sem_init(&sp->mutex, 0, 1);
    sem_init(&sp->slots, 0, (unsigned int)n);
    sem_init(&sp->items, 0, 0);
}

void sbuf_insert(sbuf_t *sp, int item) {
    sem_wait(&sp->slots);
    sem_wait(&sp->mutex);
    sp->buf[(++sp->rear) % sp->n] = item;
    sem_post(&sp->mutex);
    sem_post(&sp->items);
}

int sbuf_remove(sbuf_t *sp) {
    int item;
    sem_wait(&sp->items);
    sem_wait(&sp->mutex);
    item = sp->buf[(++sp->front) % sp->n];
    sem_post(&sp->mutex);
    sem_post(&sp->slots);
    return item;
}

static int byte_cnt;
static sem_t cnt_mutex;

static void init_echo_cnt(void) {
    sem_init(&cnt_mutex, 0, 1);
    byte_cnt = 0;
}

ssize_t write_all(int fd, const char *buf, size_t n) {
    size_t left = n;
    while (left > 0) {
        ssize_t written = write(fd, buf, left);
        if (written <= 0) return -1;
        left -= written;
        buf += written;
    }
    return n;
}

void echo_cnt(int connfd) {
    ssize_t n;
    char buf[MAXLINE];
    static pthread_once_t once = PTHREAD_ONCE_INIT;

    pthread_once(&once, init_echo_cnt);

    while ((n = read(connfd, buf, sizeof(buf))) > 0) {
        sem_wait(&cnt_mutex);
        byte_cnt += (int)n;
        printf("thread %lu received %zd (%d total) bytes on fd %d\n",
               (unsigned long)pthread_self(), n, byte_cnt, connfd);
        sem_post(&cnt_mutex);

        if (write_all(connfd, buf, (size_t)n) < 0) break;
    }
}

void *worker_thread(void *vargp) {
    (void)vargp;
    pthread_detach(pthread_self());
    while (1) {
        int connfd = sbuf_remove(&sbuf);
        echo_cnt(connfd);
        close(connfd);
    }
    return NULL;
}

int open_listenfd(int port) {
    int listenfd, optval = 1;
    struct sockaddr_in serveraddr;

    if ((listenfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }
    setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));

    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = htonl(INADDR_ANY);
    serveraddr.sin_port = htons((unsigned short)port);

    if (bind(listenfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        perror("bind");
        exit(1);
    }
    if (listen(listenfd, LISTENQ) < 0) {
        perror("listen");
        exit(1);
    }
    return listenfd;
}

int main(int argc, char **argv) {
    int listenfd, connfd, port;
    socklen_t clientlen;
    struct sockaddr_in clientaddr;
    pthread_t tid;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        exit(1);
    }

    signal(SIGPIPE, SIG_IGN);
    port = atoi(argv[1]);
    sbuf_init(&sbuf, SBUFSIZE);
    listenfd = open_listenfd(port);

    for (int i = 0; i < NTHREADS; i++)
        pthread_create(&tid, NULL, worker_thread, NULL);

    printf("Pre-threaded sbuf server listening on port %d (%d workers)...\n",
           port, NTHREADS);

    while (1) {
        clientlen = sizeof(clientaddr);
        connfd = accept(listenfd, (struct sockaddr *)&clientaddr, &clientlen);
        if (connfd >= 0)
            sbuf_insert(&sbuf, connfd);
    }
    return 0;
}


#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NITERS 100000

sem_t mutex[2];
int cnt = 0;

void *count(void *vargp) {
    int id = *(int *)vargp;
    for (int i = 0; i < NITERS; i++) {
        sem_wait(&mutex[0]);
        sem_wait(&mutex[1]);
        cnt++;
        sem_post(&mutex[id]);
        sem_post(&mutex[1 - id]);
    }
    return NULL;
}

int main(void) {
    pthread_t tid[2];
    int ids[2] = {0, 1};

    sem_init(&mutex[0], 0, 1);
    sem_init(&mutex[1], 0, 1);

    pthread_create(&tid[0], NULL, count, &ids[0]);
    pthread_create(&tid[1], NULL, count, &ids[1]);

    pthread_join(tid[0], NULL);
    pthread_join(tid[1], NULL);

    printf("cnt = %d (expected %d)\n", cnt, 2 * NITERS);

    sem_destroy(&mutex[0]);
    sem_destroy(&mutex[1]);
    return 0;
}