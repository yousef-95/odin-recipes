#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <netinet/in.h>

#define LISTENQ 1024
#define MAXLINE 1024

void sigchld_handler(int sig) {
    (void)sig;
    int old_errno = errno;
    while (waitpid(-1, NULL, WNOHANG) > 0);
    errno = old_errno;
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
        printf("[PID %d] received %zd bytes on fd %d\n", getpid(), n, connfd);
        if (write_all(connfd, buf, (size_t)n) < 0) break;
    }
}

int main(int argc, char **argv) {
    int listenfd, connfd, port;
    struct sockaddr_in clientaddr;
    socklen_t clientlen;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        exit(1);
    }

    signal(SIGPIPE, SIG_IGN);
    signal(SIGCHLD, sigchld_handler);

    port = atoi(argv[1]);
    listenfd = open_listenfd(port);
    printf("Process server listening on port %d...\n", port);

    while (1) {
        clientlen = sizeof(clientaddr);
        connfd = accept(listenfd, (struct sockaddr *)&clientaddr, &clientlen);
        if (connfd < 0) {
            if (errno == EINTR) continue;
            perror("accept");
            continue;
        }

        if (fork() == 0) {
            close(listenfd); /* Child closes listening socket */
            echo(connfd);    /* Child services client */
            close(connfd);   /* Child closes connected socket */
            exit(0);
        }
        close(connfd);       /* Parent closes connected socket */
    }
    return 0;
}