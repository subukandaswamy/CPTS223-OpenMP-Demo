// The counter from 04_race, made correct three ways: critical, atomic, reduction.
// Each version is timed, so we can see what each fix costs.
#include <iostream>
#include <iomanip>
#include <omp.h>

int main() {
    const int N = 4000000;
    double start, t_critical, t_atomic, t_reduction;

    int counter1 = 0;
    start = omp_get_wtime();
    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        #pragma omp critical
        counter1++;                          // one thread at a time, every iteration
    }
    t_critical = omp_get_wtime() - start;

    int counter2 = 0;
    start = omp_get_wtime();
    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        #pragma omp atomic
        counter2++;                          // one step, but still one shared variable
    }
    t_atomic = omp_get_wtime() - start;

    int counter3 = 0;
    start = omp_get_wtime();
    #pragma omp parallel for reduction(+:counter3)
    for (int i = 0; i < N; i++) {
        counter3++;                          // each thread adds to its own private copy
    }                                        // the copies are added together at the end
    t_reduction = omp_get_wtime() - start;

    std::cout << "Threads: " << omp_get_max_threads() << "   Expected: " << N << "\n\n";
    std::cout << std::fixed << std::setprecision(4);
    std::cout << "critical:   " << counter1 << "   " << t_critical  << " s\n";
    std::cout << "atomic:     " << counter2 << "   " << t_atomic    << " s\n";
    std::cout << "reduction:  " << counter3 << "   " << t_reduction << " s\n";
    return 0;
}
