// The same loop, made safe two ways: critical and atomic.
#include <iostream>
#include <omp.h>

int main() {
    const int N = 4000000;

    int counter1 = 0;
    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        #pragma omp critical
        {
            counter1++;                      // one thread at a time in this block
        }
    }

    int counter2 = 0;
    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        #pragma omp atomic
        counter2++;                          // a single update done as one step
    }

    std::cout << "Expected:      " << N << std::endl;
    std::cout << "With critical: " << counter1 << std::endl;
    std::cout << "With atomic:   " << counter2 << std::endl;
    return 0;
}
