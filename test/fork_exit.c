#include <stdio.h>
#include <unistd.h>
#include <stdlib.h> // Needed for exit() and atexit()

// This is the cleanup function from Slide 31
void cleanup() {
    printf("Cleaning up... (Process ID: %d)\n", getpid());
}

int main() {
    printf("Step 1: Program starts. Registering cleanup function...\n");
    
    // Register the cleanup function
    // This is like saying: "Whoever I am, when I die, run cleanup()"
    atexit(cleanup);

    printf("Step 2: About to fork...\n");
    pid_t pid = fork();

    if (pid < 0) {
        fprintf(stderr, "Fork failed!\n");
        return 1;
    } 
    else if (pid == 0) {
        printf("[CHILD] I am the child. I'm exiting now!\n");
        exit(0); // This will trigger the cleanup function
    } 
    else {
        printf("[PARENT] I am the parent. I'm exiting now!\n");
        exit(0); // This will also trigger the cleanup function
    }

    return 0;
}
