#include <stdio.h>
#include <omp.h>

void sync_1(void) {
    int counter = 0;
    #pragma omp parallel num_threads(4)
    {
        for (int i = 0; i < 10000; i++) {
            #pragma omp atomic
            counter++;
        }
    }
    printf("sync_1 (atomic)   final counter: %d\n", counter);
}

void sync_2(void) {
    int counter = 0;
    #pragma omp parallel num_threads(4)
    {
        for (int i = 0; i < 10000; i++) {
            #pragma omp critical
            {
                counter++;
            }
        }
    }
    printf("sync_2 (critical) final counter: %d\n", counter);
}

int main(void) {
    sync_1();
    sync_2();
    return 0;
}


#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <niters>\n", argv[0]);
        return 1;
    }

    int cnt = 0;
    int niters = atoi(argv[1]);
    int i, n = 4;

    #pragma omp parallel num_threads(n) default(none) shared(niters, cnt) private(i)
    {
        printf("Thread %d is adding.\n", omp_get_thread_num());
        for (i = 0; i < niters; i++) {
            #pragma omp atomic
            cnt++;
        }
    }

    if (cnt != (n * niters))
        printf("BOOM! cnt=%d\n", cnt);
    else
        printf("OK cnt=%d\n", cnt);

    return 0;
}


#include <stdio.h>
#include <omp.h>

int main(void) {
    printf("=== 1. parallel for ===\n");
    #pragma omp parallel for num_threads(4)
    for (int i = 0; i < 10; i++)
        printf("T%d: %d\n", omp_get_thread_num(), i);

    printf("\n=== 2. parallel sections ===\n");
    #pragma omp parallel sections num_threads(4)
    {
        #pragma omp section
        for (int i = 0; i < 5; i++)
            printf("Section 1 (T%d): %d\n", omp_get_thread_num(), i);

        #pragma omp section
        for (int i = 5; i < 10; i++)
            printf("Section 2 (T%d): %d\n", omp_get_thread_num(), i);
    }

    printf("\n=== 3. single ===\n");
    #pragma omp parallel num_threads(4)
    {
        #pragma omp single
        for (int i = 0; i < 10; i++)
            printf("Single (T%d): %d\n", omp_get_thread_num(), i);
    }

    printf("\n=== 4. single + task ===\n");
    #pragma omp parallel num_threads(4)
    {
        #pragma omp single
        for (int i = 0; i < 10; i++) {
            #pragma omp task firstprivate(i)
            {
                printf("Task on T%d: %d\n", omp_get_thread_num(), i);
            }
        }
    }

    return 0;
}


#include <stdio.h>
#include <omp.h>

#define N 1000

int main(void) {
    int a[N];

    #pragma omp parallel
    {
        #pragma omp single
        {
            /* Let OpenMP automatically divide the loop into tasks */
            #pragma omp taskloop
            for (int i = 0; i < N; i++) {
                a[i] = i * 2;
            }
        }
    }

    printf("Done! a[0]=%d, a[500]=%d, a[999]=%d\n", a[0], a[500], a[999]);
    return 0;
}