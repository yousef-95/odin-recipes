#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define LISTENQ 1024
#define MAXLINE 1024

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

void echo(int connfd) {
    ssize_t n;
    char buf[MAXLINE];
    while ((n = read(connfd, buf, sizeof(buf))) > 0) {
        printf("[Thread %lu] received %zd bytes on fd %d\n",
               (unsigned long)pthread_self(), n, connfd);
        if (write_all(connfd, buf, (size_t)n) < 0) break;
    }
}

void *echo_thread(void *vargp) {
    int connfd = *((int *)vargp);
    pthread_detach(pthread_self());
    free(vargp);
    echo(connfd);
    close(connfd);
    return NULL;
}

int main(int argc, char **argv) {
    int listenfd, port;
    struct sockaddr_in clientaddr;
    socklen_t clientlen;
    pthread_t tid;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        exit(1);
    }

    signal(SIGPIPE, SIG_IGN);
    port = atoi(argv[1]);
    listenfd = open_listenfd(port);
    printf("Thread server listening on port %d...\n", port);

    while (1) {
        clientlen = sizeof(clientaddr);
        int *connfdp = malloc(sizeof(int));
        if (!connfdp) {
            perror("malloc");
            continue;
        }
        *connfdp = accept(listenfd, (struct sockaddr *)&clientaddr, &clientlen);
        if (*connfdp < 0) {
            perror("accept");
            free(connfdp);
            continue;
        }
        if (pthread_create(&tid, NULL, echo_thread, connfdp) != 0) {
            perror("pthread_create");
            close(*connfdp);
            free(connfdp);
        }
    }
    return 0;
}