// A race condition: every thread updates the same shared counter.
#include <iostream>
#include <omp.h>

int main() {
    const int N = 4000000;
    int counter = 0;                         // declared before the block: shared

    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        counter++;                           // read, add 1, write back: not one step
    }

    std::cout << "Expected: " << N << std::endl;
    std::cout << "Got:      " << counter << std::endl;
    return 0;
}
