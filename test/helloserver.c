#include "csapp.h"

#define SA struct sockaddr
int op_listenfd(int port){
	int listenfd;
	int optival = 1;
	struct sockaddr_in serveraddr;

	if ((listenfd = socket(AF_INET , SOCK_STREAM ,0)) < 0){
		return -1;
	}

	memset(&serveraddr , 0 ,sizeof(serveraddr));
	serveraddr.sin_family = AF_INET;
	serveraddr.sin_addr.s_addr = htonl(INADDR_ANY);
	serveraddr.sin_port = htons(port);

	if (bind(listenfd , (SA *)&serveraddr , sizeof(serveraddr)) < 0){
		return -1;
	}

	if (listen(listenfd , LISTENQ) < 0){
		return -1;
	}

	return listenfd;
}

int main(int argc , char ** argv){
	int listenfd;
	int connfd;
	int port;
	socklen_t clientlen;
	struct sockaddr_in clientaddr;

	if (argc != 2){
		fprintf(stderr , "Usage:./helloserver %s" , argv[0]);
		exit(0);
	}
	else{
		port = atoi(argv[1]);
	}

	listenfd = op_listenfd(port);

	while(1){
		clientlen = sizeof(clientaddr);
		connfd = accept(listenfd , (SA*)&clientaddr , &clientlen);
		char*buf = "hello from the server\n";
		rio_writen(connfd , buf , strlen(buf));

		close(connfd);
	}
}
