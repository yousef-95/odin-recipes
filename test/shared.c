#include <stdio.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>  // ADDED: Required for wait()
#include <string.h>
#include <stdlib.h>

int main(int argc, char**argv){
    void *buf;
    int size = 64;
    pid_t pid;

    /* 1. Allocate shared memory */
    // FIXED: Replaced '&start' with 'NULL'. Replaced MAP_ANON with MAP_ANONYMOUS
    buf = mmap(NULL, size, PROT_READ|PROT_WRITE, MAP_SHARED|MAP_ANONYMOUS, 0, 0);
    
    // FIXED: mmap returns MAP_FAILED on error, not NULL
    if(buf == MAP_FAILED){
        fprintf(stderr, "Memory pages couldn't be allocated.\n");
        exit(1);
    }

    /* 2. Fork a child process */
    if( (pid = fork()) == 0 ){
        char *msg = "Child's message to the parent.";
        strncpy(buf, msg, strlen(msg));
        exit(0);
    } else {
        int child_stat;
        wait(&child_stat); // Wait for the child to finish writing
        puts(buf);         // Parent reads from the shared memory
        puts("Message done.");
    }
    
    // Good practice: unmap the memory
    munmap(buf, size);
    return 0;
}
