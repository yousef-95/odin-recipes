#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
//#include <netdb.h>
//#include <arpa/inet.h>
//#include <netinet/in.h>
#include "csapp.h"
#define MAXLINE 8192
#define SA struct sockaddr


/*
strcut in_addr{
	unsigned int s_addr;
};
strcut hostent{
	char * h_name;
	char ** h_aliases;
	int h_addrtype;
	int h_length;
	char ** h_addr_list;
};

struct sockaddr_in {
	unsigned short sin_family;
	unsigned short sin_port;
	struct in_addr sin_addr;
	unsigned char sin_zero[8];
};

struct sockaddr {
	unsigned short sa_family;
	char sa_data[14];
};
*/
int op_clientfd(char * hostname , int port){
	int clientfd;
	struct hostent *hp;
	struct sockaddr_in serveraddr;

	if ((clientfd = socket (AF_INET , SOCK_STREAM , 0)) < 0){
		return -1;
	}

	if ((hp = gethostbyname(hostname)) == NULL){
		return -2;
	}

	memset (&serveraddr , 0 , sizeof(serveraddr));
	serveraddr.sin_family = AF_INET;
	memmove(&serveraddr.sin_addr.s_addr , hp->h_addr_list[0] , hp->h_length);
	
	serveraddr.sin_port = htons(port);

	if (connect(clientfd ,(SA *) &serveraddr , sizeof(serveraddr)) < 0){
		close(clientfd);
		return -1;
	}
	return clientfd;
}




int main(int argc , char **argv){
	int clientfd;
	char *host;
	char buf[8000];
	rio_t rio;
	int port;

	host = argv[1];
	port = atoi(argv[2]);

	clientfd = op_clientfd(host , port);
	Rio_readinitb(&rio , clientfd);
	printf("type : ");
	fflush(stdout);

	while(Fgets(buf , 8000 , stdin) != NULL){
		Rio_writen(clientfd , buf , strlen(buf));
		Rio_readlineb(&rio , buf , 8000);
		printf("echo : ");
		Fputs(buf , stdout);
		printf("type : ");
		fflush(stdout);
	}
	close(clientfd);
	exit(0);
}
