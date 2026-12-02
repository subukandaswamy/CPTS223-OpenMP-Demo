// The same idea with OpenMP: one pragma forks the team and joins it.
#include <iostream>
#include <omp.h>

int main() {
    #pragma omp parallel
    {
        int tid = omp_get_thread_num();      // private: declared inside the block
        long work = 0;
        for (long k = 0; k < 20000000; k++) work += k;   // some work before printing
        int team = omp_get_num_threads();
        std::cout << "Hello from thread " << tid << " of " << team << std::endl;
    }   // implicit join: only the master thread continues past this brace

    std::cout << "All threads done" << std::endl;
    return 0;
}
