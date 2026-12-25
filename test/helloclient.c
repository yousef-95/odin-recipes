#include "csapp.h"

#define SA struct sockaddr

int op_clientfd(char *hostname ,int port){

	int clientfd;
	struct sockaddr_in serveraddr;
	struct hostent *hp;

	if ((clientfd = socket(AF_INET , SOCK_STREAM ,0 )) < 0){
		return -1;
	}
	if ((hp = gethostbyname(hostname)) == NULL){
		return -1;
	}

	memset(&serveraddr , 0 , sizeof(serveraddr));
	serveraddr.sin_family = AF_INET;
	memmove(&serveraddr.sin_addr.s_addr , hp->h_addr_list[0] , hp->h_length);
	serveraddr.sin_port = htons(port);

	if (connect(clientfd , (SA*)&serveraddr , sizeof(serveraddr)) < 0){
		return -1;
	}

	return clientfd;
}

int main(int argc , char **argv){

	int clientfd;
	int port;
	rio_t rio;
	char *host;
	int n;
	char buf[2000];

	host = argv[1];
	port = atoi(argv[2]);

	clientfd = op_clientfd(host , port);
	if (clientfd < 0) {
   		 fprintf(stderr, "Error: Could not connect to server\n");
    		exit(1);
	}

	rio_readinitb(&rio , clientfd);
	while ((n = rio_readlineb(&rio , buf , 2000)) > 0){
		rio_writen(STDOUT_FILENO , buf , n);
	}

	close(clientfd);
	return 0;
}
