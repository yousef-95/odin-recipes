#include "csapp.h"


#define SA struct sockaddr

void upper_case(char *buf) {
    for (int i = 0; buf[i]; i++) {
        if (buf[i] >= 'a' && buf[i] <= 'z') {
            buf[i] = buf[i] - 32;
        }
    }
}


int op_listenfd(int port){
        int listenfd;
	int optval = 1;
        struct sockaddr_in serveraddr;

        if ((listenfd = socket(AF_INET , SOCK_STREAM , 0)) < 0){
                return -1;
        }

        memset(&serveraddr , 0 , sizeof(serveraddr));
        serveraddr.sin_family = AF_INET;
        serveraddr.sin_addr.s_addr = htonl(INADDR_ANY);
        serveraddr.sin_port = htons((unsigned short) port);

        if (bind(listenfd , (SA*)&serveraddr , sizeof(serveraddr)) < 0){
                return -1;
        }

        if (listen(listenfd , LISTENQ) < 0){
                return -1;
        }
        return listenfd;
}
void echo (int connfd){
	size_t n ;
	char buf[MAXLINE];
	rio_t rio;

	Rio_readinitb(&rio , connfd);
	while((n = Rio_readlineb(&rio , buf , MAXLINE)) != 0) {
		upper_case(buf);
		rio_writen(connfd , buf , n);
		printf("server received %d bytes\n" , n);
	}
}

int main(int argc , char **argv){
	int listenfd;
	int connfd;
	socklen_t clientlen;
	struct sockaddr_in clientaddr;
	int port;

	struct hostent *hp;
	char *haddrp;
	unsigned short client_port;

	if (argc != 2){
		fprintf(stderr , "usage: %s <port>\n" , argv[0]);
		exit(0);
	}

	port = atoi (argv[1]);

	listenfd = op_listenfd(port);
	while (1){
		clientlen = sizeof(clientaddr);
		connfd = accept(listenfd , (SA*)&clientaddr , &clientlen);
		hp = gethostbyaddr(&clientaddr.sin_addr , sizeof(clientaddr.sin_addr) , AF_INET);
		haddrp = inet_ntoa(clientaddr.sin_addr);
		client_port = ntohs(clientaddr.sin_port);
		char *hostname;
		if (hp != NULL){
			hostname = hp->h_name;
		}
		else{
			hostname = "unknown";
		}
		printf("server connected to %s (%s), port %u\n" , hostname , haddrp, client_port);

		echo(connfd);
		close(connfd);
	}

	
}
