#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <errno.h>

#define DEF_MODE 	S_IRUSR|S_IWUSR|S_IRGRP|S_IWGRP|S_IROTH
#define DEF_UMASK	S_IRGRP

char buf[1000];

ssize_t rioreadn(int fd , void *usrbuf , size_t n){
	size_t nleft = n;
	ssize_t nread;
	char *buf = usrbuf;

	while (nleft > 0){
		if ((nread = read (fd , buf, nleft)) < 0) {
			if (errno == EINTR){
				nread = 0;}
			else {
				return -1;}
		}else if (nread == 0){
			break;
		}
		nleft -= nread;
		buf += nread;
	}
	return (n-nleft);
}

ssize_t rio_writen(int fd , void *usrbuf , size_t n){
	size_t nleft = n;
	ssize_t nwritten;
	char* buf = usrbuf;

	while (nleft > 0){
		if ((nwritten  = write(fd , buf , nleft)) <= 0) {
			if (errno == EINTR){
				nwritten = 0;
			}else{
				return -1;}
		}
		nleft -= nwritten;
		buf += nwritten;
	}
	return n;
}

int main(){
	int fd1 , fd2;
	
	fd1 = open ("1_io.txt" ,O_RDONLY|O_APPEND , 02);
	ssize_t bytes_read = rioreadn(STDIN_FILENO , buf , sizeof(buf));
	if (bytes_read > 0){
		rio_writen(fd1 , buf , bytes_read);
	}
	close(fd1);
	exit(0);
}
