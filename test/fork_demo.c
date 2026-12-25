#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
int main(){
	int x = 1;
	printf("Before fork: Process ID = %d,x = %d\n", getpid(), x);
	printf("-------------------------------------------------\n");

	pid_t pid = fork();
	if (pid < 0){
		fprintf(stderr , "Failed\n");
		return 1;}
	
	else if (pid == 0){
		x = x+5;
		printf("[CHILD]  PID: %d | I see pid as 0 | x is now: %d\n", getpid(), x);
		printf ("[CHILD] I run first\n");
	}
	
	else {
		wait (NULL);
		x = x+10;
		printf("[PARENT] PID: %d | I see pid as %d | x is now: %d\n", getpid(), pid, x);
		printf("[PARENT] I run only after the child is done\n");
	}

	printf("Final check - Process %d says x is %d\n", getpid(), x);
  	printf("--------------------------------------------------\n");
    	return 0;
}
