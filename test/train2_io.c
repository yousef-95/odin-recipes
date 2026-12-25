#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <errno.h>
#include <unistd.h>
#include <sys/stat.h>
#include <dirent.h>
#include <time.h>

void dirf (char *dir_name){
	DIR *dir;
	struct dirent *de;

	if (!(dir = opendir(dir_name))){
		printf("FAILD");
		return;
	}
	while (0 != (de = readdir(dir))){
		printf("file : %s\n" , de->d_name);
		printf("--- inode : %llu\n\n" , de->d_ino);
	}
	closedir(dir);
}

int main(int argc , char **argv){
	if (argc < 2) {
   		 printf("Usage: %s <filename>\n", argv[0]);
    		exit(1);
	}
	struct stat Stat;
	char *type , *readok;

	stat(argv[1] , &Stat);
	if (S_ISREG(Stat.st_mode))
		type = "regular";
	else if (S_ISDIR(Stat.st_mode))
		type = "directory";
	else 
		type = "other";

	if ((Stat.st_mode & S_IRUSR))
		readok = "yes";
	else
		readok = "no";

	char * lastmo;
	
	printf("type : %s , read = %s , size : %ld , last : %s\n" , type , readok ,  Stat.st_size , ctime(&Stat.st_mtime));

	dirf(".");
	exit(0);
}
