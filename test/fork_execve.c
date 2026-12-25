#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main() {
    // --- SLIDE 42: Environment Variables ---
    char *user = getenv("USER"); 
    printf("Step 1: My current user is: %s\n", user);

    // Let's change an environment variable for this process
    setenv("MY_VAR", "Hello_Systems_Programming", 1);
    printf("Step 2: I just set MY_VAR to 'Hello_Systems_Programming'\n");

    printf("Step 3: Forking to run a new program...\n");
    pid_t pid = fork();

    if (pid == 0) {
        // --- SLIDE 41: The Fork-Exec Pattern ---
        printf("[CHILD] I am replacing myself with /bin/ls\n");

        // We define the arguments for 'ls'
        // argv[0] = program name, argv[1] = flag, argv[2] = NULL
        char *args[] = {"/bin/ls", "-l", NULL};
        
        // We pass the current environment (environ) to the new program
        extern char **environ; 

        // --- SLIDE 40: The Brain Swap ---
        execve(args[0], args, environ);

        // This line will NEVER print if execve works!
        printf("This will only print if execve FAILS!\n");
    } 
    else {
        // Parent waits for the child to finish
        wait(NULL);
        printf("[PARENT] The child has finished. I am still alive!\n");
    }

    return 0;
}
