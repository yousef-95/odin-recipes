#include <stdio.h>
#include <stdlib.h>

/* ==========================================
   PART 1: COMPILE-TIME INTERPOSITION
   ========================================== */
#ifdef COMPILETIME
#include <malloc.h>

void *mymalloc(size_t size) {
    void *ptr = malloc(size); // Calls the REAL malloc because macros are only in localmalloc.h
    printf("COMPILETIME: malloc(%d)=%p\n", (int)size, ptr);
    return ptr;
}

void myfree(void *ptr) {
    free(ptr);
    printf("COMPILETIME: free(%p)\n", ptr);
}
#endif


/* ==========================================
   PART 2: RUNTIME INTERPOSITION
   ========================================== */
#ifdef RUNTIME
#define _GNU_SOURCE
#include <dlfcn.h>

void *malloc(size_t size) {
    void *(*mallocp)(size_t);
    char *error;

    /* Get the address of the real libc malloc */
    mallocp = dlsym(RTLD_NEXT, "malloc");
    if ((error = dlerror()) != NULL) {
        fputs(error, stderr);
        exit(1);
    }

    char *ptr = mallocp(size);
    
    /* WARNING: See note at the bottom about printf */
    printf("RUNTIME: malloc(%d)=%p\n", (int)size, ptr);
    return ptr;
}

void free(void *ptr) {
    void (*freep)(void *) = NULL;
    char *error;

    if (!ptr) return;

    /* Get the address of the real libc free */
    freep = dlsym(RTLD_NEXT, "free");
    if ((error = dlerror()) != NULL) {
        fputs(error, stderr);
        exit(1);
    }

    freep(ptr);
    printf("RUNTIME: free(%p)\n", ptr);
}
#endif
