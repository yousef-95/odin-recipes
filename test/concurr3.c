#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>

#define LISTENQ 1024
#define MAXLINE 1024

typedef struct {                /* Pool of connected descriptors */
    int maxfd;                  /* Largest descriptor in read_set */
    fd_set read_set;            /* Set of all active descriptors */
    fd_set ready_set;           /* Subset of descriptors ready for reading */
    int nready;                 /* Number of ready descriptors from select */
    int maxi;                   /* Highwater index into client array */
    int clientfd[FD_SETSIZE];   /* Set of active descriptors */
} pool;

int byte_cnt = 0; /* Total bytes received by server */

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

void init_pool(int listenfd, pool *p) {
    p->maxi = -1;
    for (int i = 0; i < FD_SETSIZE; i++)
        p->clientfd[i] = -1;

    p->maxfd = listenfd;
    FD_ZERO(&p->read_set);
    FD_SET(listenfd, &p->read_set);
}

void add_client(int connfd, pool *p) {
    int i;
    p->nready--;
    for (i = 0; i < FD_SETSIZE; i++) {
        if (p->clientfd[i] < 0) {
            p->clientfd[i] = connfd;
            FD_SET(connfd, &p->read_set);
            if (connfd > p->maxfd)
                p->maxfd = connfd;
            if (i > p->maxi)
                p->maxi = i;
            printf("Added client on fd %d (slot %d)\n", connfd, i);
            break;
        }
    }
    if (i == FD_SETSIZE) {
        fprintf(stderr, "add_client error: Too many clients\n");
        close(connfd);
    }
}

void check_clients(pool *p) {
    int i, connfd;
    ssize_t n;
    char buf[MAXLINE];

    for (i = 0; (i <= p->maxi) && (p->nready > 0); i++) {
        connfd = p->clientfd[i];

        if ((connfd > 0) && FD_ISSET(connfd, &p->ready_set)) {
            p->nready--;
            if ((n = read(connfd, buf, sizeof(buf))) > 0) {
                byte_cnt += (int)n;
                printf("Server received %zd (%d total) bytes on fd %d\n",
                       n, byte_cnt, connfd);
                write_all(connfd, buf, (size_t)n);
            } else {
                /* EOF or error: remove descriptor from pool */
                printf("Client on fd %d disconnected\n", connfd);
                close(connfd);
                FD_CLR(connfd, &p->read_set);
                p->clientfd[i] = -1;
            }
        }
    }
}

int main(int argc, char **argv) {
    int listenfd, connfd, port;
    socklen_t clientlen;
    struct sockaddr_in clientaddr;
    static pool pool;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        exit(1);
    }

    signal(SIGPIPE, SIG_IGN);
    port = atoi(argv[1]);
    listenfd = open_listenfd(port);
    init_pool(listenfd, &pool);
    printf("Select server listening on port %d...\n", port);

    while (1) {
        pool.ready_set = pool.read_set;
        pool.nready = select(pool.maxfd + 1, &pool.ready_set, NULL, NULL, NULL);
        if (pool.nready < 0) {
            perror("select");
            continue;
        }

        if (FD_ISSET(listenfd, &pool.ready_set)) {
            clientlen = sizeof(clientaddr);
            connfd = accept(listenfd, (struct sockaddr *)&clientaddr, &clientlen);
            if (connfd >= 0)
                add_client(connfd, &pool);
        }

        check_clients(&pool);
    }
    return 0;
}