#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

void cleanup() {
    printf("Cleanup is running! (PID: %d)\n", getpid());
}

int main() {
    printf("Step 1: Forking first...\n");
    pid_t pid = fork();

    if (pid == 0) {
        // CHILD
        printf("[CHILD] I am the child. I did NOT call atexit.\n");
        exit(0); 
    } else {
        // PARENT
        printf("[PARENT] I am the parent. I will now call atexit.\n");
        atexit(cleanup); // Registration happens AFTER the fork
        
        printf("[PARENT] I am exiting now.\n");
        exit(0);
    }
    return 0;
}
