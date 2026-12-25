#include <stdio.h>
#include <omp.h>

int main(void) {
    printf("Sequential part: Before parallel region\n");

    #pragma omp parallel num_threads(4)
    {
        int thread_id = omp_get_thread_num();
        int total_threads = omp_get_num_threads();
        printf("Hello from thread %d of %d\n", thread_id, total_threads);
    }

    printf("Sequential part: After parallel region\n");
    return 0;
}

#include <stdio.h>
#include <omp.h>

int main(void) {
    int shared_var = 0;

    #pragma omp parallel num_threads(4) default(none) shared(shared_var)
    {
        int private_var = omp_get_thread_num(); /* Private by default */

        #pragma omp critical
        {
            printf("Thread %d: private_var = %d, shared_var = %d\n",
                   omp_get_thread_num(), private_var, shared_var);
            shared_var += private_var;
        }
    }

    printf("Final value of shared_var: %d\n", shared_var);
    return 0;
}


#include <stdio.h>
#include <omp.h>

#define SIZE 16

int main(void) {
    int a[SIZE];

    for (int i = 0; i < SIZE; i++)
        a[i] = i;

    #pragma omp parallel for
    for (int i = 0; i < SIZE; i++) {
        a[i] = a[i] * 2;
        printf("Thread %d processes element %d: %d\n",
               omp_get_thread_num(), i, a[i]);
    }

    return 0;
}


#include <stdio.h>
#include <omp.h>

#define N 16

int main(void) {
    printf("=== schedule(static, 4) ===\n");
    #pragma omp parallel for num_threads(4) schedule(static, 4)
    for (int i = 0; i < N; i++) {
        printf("Thread %d -> iteration %d\n", omp_get_thread_num(), i);
    }

    printf("\n=== schedule(dynamic, 4) ===\n");
    #pragma omp parallel for num_threads(4) schedule(dynamic, 4)
    for (int i = 0; i < N; i++) {
        printf("Thread %d -> iteration %d\n", omp_get_thread_num(), i);
    }

    return 0;
}


#include <stdio.h>
#include <omp.h>

void count_reduction(int niters, int n) {
    int cnt = 0;

    #pragma omp parallel for reduction(+ : cnt) num_threads(n)
    for (int i = 0; i < n * niters; i++)
        cnt++;

    printf("Reduction cnt = %d (expected %d)\n", cnt, n * niters);
}

int main(void) {
    count_reduction(100000, 4);
    return 0;
}

