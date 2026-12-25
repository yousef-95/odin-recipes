#include "csapp.h"
#include "io.h
#define SA struct sockaddr

int op_client(char *hostname , int port){
	int clientfd;
	struct sockaddr_in serveraddr;
	struct hostent *hp;

	if ((clientfd = socket(AF_INET , SOCK_STREAM , 0)) < 0){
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
	char *hostname;
	char buf[8000];
	rio_t rio;
	int n;
	char *string;

	if (argc != 4){
		fprintf(stderr , "ERROR\n");
		exit(0);
	}

	port = atoi(argv[2]);
	hostname = argv[1];
	string = argv[3];
	rio_readinitb(&rio , clientfd);
	int count = 0;
	clientfd = op_client(hostname , port);
	while (( n = rio_readlineb(&rio , buf , 8000)) > 0){
		if (strstr(buf ,string) != NULL){
			count++;
		}
	}

	printf("the count : %d\n" , count);
	close(clientfd);
	return 0;
}
