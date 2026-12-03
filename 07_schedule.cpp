// Uneven work: iteration i costs i units, so the last iterations are the heaviest.
// schedule(static) hands each thread one block of iterations when the loop starts.
// schedule(dynamic, 1) hands out one iteration at a time to whichever thread is free.
#include <iostream>
#include <iomanip>
#include <vector>
#include <cmath>
#include <omp.h>

const int N = 32;                            // loop iterations
const long UNIT = 2000000;                   // inner steps in one unit of work

double work(int i) {                         // takes time proportional to i
    double x = 0.0;
    for (long k = 0; k < i * UNIT; k++) {
        x += std::sqrt((double)k);
    }
    return x;
}

void report(const char* name, const std::vector<int>& units,
            const std::vector<double>& busy, double total) {
    std::cout << name << "\n";
    for (size_t t = 0; t < units.size(); t++) {
        std::cout << "  thread " << t << ": " << std::setw(4) << units[t]
                  << " units of work, busy " << busy[t] << " s\n";
    }
    std::cout << "  whole loop: " << total << " s\n\n";
}

int main() {
    int p = omp_get_max_threads();
    std::vector<double> result(N);
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Threads: " << p << "\n\n";

    // static: the split is fixed when the loop starts
    std::vector<int> units(p, 0);
    std::vector<double> busy(p, 0.0);
    double start = omp_get_wtime();
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < N; i++) {
        int tid = omp_get_thread_num();
        double t0 = omp_get_wtime();
        result[i] = work(i);
        busy[tid] += omp_get_wtime() - t0;   // each thread writes only its own slot
        units[tid] += i;
    }
    report("schedule(static)", units, busy, omp_get_wtime() - start);

    // dynamic: a free thread takes the next iteration
    units.assign(p, 0);
    busy.assign(p, 0.0);
    start = omp_get_wtime();
    #pragma omp parallel for schedule(dynamic, 1)
    for (int i = 0; i < N; i++) {
        int tid = omp_get_thread_num();
        double t0 = omp_get_wtime();
        result[i] = work(i);
        busy[tid] += omp_get_wtime() - t0;
        units[tid] += i;
    }
    report("schedule(dynamic, 1)", units, busy, omp_get_wtime() - start);

    double check = 0.0;                      // use the results so the compiler keeps the work
    for (double r : result) check += r;
    std::cout << "(checksum " << std::setprecision(0) << check << ")\n";
    return 0;
}
