#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

#define N 5  // We will create 5 children

int main() {
    pid_t pid[N];
    int child_status;
    int i;

    printf("Parent: Creating %d children...\n", N);
    printf("--------------------------------------------------\n");

    // PHASE 1: THE CREATION (The first loop)
    for (i = 0; i < N; i++) {
        pid[i] = fork();

        if (pid[i] == 0) {
            // This is the CHILD process
            int exit_code = 100 + i;
            printf("[CHILD %d] My PID is %d. I am exiting with status: %d\n", i, getpid(), exit_code);
            
            // The child leaves its "note" and dies here
            exit(exit_code); 
        }
        // Parent continues to the next iteration of the loop to fork more children
    }

    // PHASE 2: THE REAPING (The second loop)
    printf("--------------------------------------------------\n");
    printf("Parent: All children created. Now I will reap them...\n");

   // for (i = 0; i < N; i++) {
        // wait() pauses the parent until ANY child dies
        // It puts the child's exit note into 'child_status'
        // pid_t wpid = wait(&child_status);
	pid_t wpid = waitpid(pid[4], &child_status, 0);

        // Check if the child exited normally (WIFEXITED)
        if (WIFEXITED(child_status)) {
            // Extract the actual number (100, 101, etc.) using WEXITSTATUS
            int status_value = WEXITSTATUS(child_status);
            printf("[PARENT] Reaped Child (PID: %d). Exit status was: %d\n", wpid, status_value);
        } else {
            printf("[PARENT] Child %d terminated abnormally\n", wpid);
        }
   // }

    printf("--------------------------------------------------\n");
    printf("Parent: All children reaped. I can finally exit.\n");

    return 0;
}
