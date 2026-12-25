#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    // 1. Parent opens the file in "a+" mode (Append and Read)
    // "a+" ensures that we add to the end of the file instead of overwriting it.
    FILE *fptr = fopen("shared_file.txt", "a+");

    if (fptr == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    printf("Parent opened the file. Now forking...\n");

    pid_t pid = fork();

    if (pid < 0) {
        printf("Fork failed!\n");
        return 1;
    } 
    else if (pid == 0) {
        // --- CHILD PROCESS ---
        // The child inherits the open file pointer 'fptr'
        fprintf(fptr, "Child writes.\n");
        printf("[CHILD] I wrote to the file.\n");
        fclose(fptr); // Close the child's copy of the pointer
        return 0;
    } 
    else {
        // --- PARENT PROCESS ---
        // Wait for the child to finish first so the output is easy to read
        wait(NULL); 

        // The parent uses the SAME fptr. 
        // Because they share the file offset, the parent starts writing 
        // EXACTLY where the child stopped.
        fprintf(fptr, "Parent writes.\n");
        printf("[PARENT] I wrote to the file.\n");
        fclose(fptr); // Close the parent's copy of the pointer
    }

    return 0;
}
