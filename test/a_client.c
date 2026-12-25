#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

ssize_t writen(int fd, const void *buf, size_t n);
ssize_t readline(int fd, char *buf, size_t maxlen);

#define SA struct sockaddr

int main() {
    int clientfd;
    struct sockaddr_in serveraddr;
    char buf[8000];
    
    clientfd = socket(AF_INET, SOCK_STREAM, 0);
    if (clientfd < 0) return 1;

    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(55001);
    inet_pton(AF_INET, "127.0.0.1", &serveraddr.sin_addr);

    if (connect(clientfd, (SA *)&serveraddr, sizeof(serveraddr)) < 0) {
        return 1;
    }

    writen(clientfd, "HELLO\n", 6);
    readline(clientfd, buf, sizeof(buf));

    char filename[256];
    int len;
    char first, last;
    
    sscanf(buf, "%s %d:%c:%c", filename, &len, &first, &last);

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return 1;
    }

    char line[8000];
    char middle[256] = "";
    int found = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        char *pos = line;
        
        while ((pos = strchr(pos, first)) != NULL) {
            if (*(pos + len - 1) == last) {
                strncpy(middle, pos + 1, len - 2);
                middle[len - 2] = '\0';
                found = 1;
                break;
            }
            pos++;
        }
        if (found) break;
    }
    fclose(fp);

    char out_buf[512];
    snprintf(out_buf, sizeof(out_buf), "STR:%s\n", middle);
    writen(clientfd, out_buf, strlen(out_buf));

    readline(clientfd, buf, sizeof(buf));
    writen(clientfd, "BYE\n", 4);
    readline(clientfd, buf, sizeof(buf));
    
    close(clientfd);

    return 0;
}
