// Speedup: the same computation timed with 1, 2, 4 and 8 threads.
// It estimates pi by adding up many thin rectangles under 4 / (1 + x^2) from 0 to 1.
#include <iostream>
#include <iomanip>
#include <omp.h>

const long N = 400000000;                    // number of rectangles

double estimate_pi(int threads) {
    double width = 1.0 / N;
    double sum = 0.0;
    #pragma omp parallel for num_threads(threads) reduction(+:sum)
    for (long i = 0; i < N; i++) {
        double x = (i + 0.5) * width;        // middle of rectangle i
        sum += 4.0 / (1.0 + x * x);
    }
    return sum * width;
}

int main() {
    std::cout << "Cores on this machine: " << omp_get_num_procs() << "\n\n";
    std::cout << "threads   time (s)   speedup   efficiency   pi\n";

    double t_serial = 0.0;
    for (int p = 1; p <= 8; p *= 2) {
        double start = omp_get_wtime();
        double pi = estimate_pi(p);
        double t = omp_get_wtime() - start;
        if (p == 1) t_serial = t;

        double speedup = t_serial / t;
        double efficiency = speedup / p;
        std::cout << std::fixed
                  << std::setw(7) << p
                  << std::setw(11) << std::setprecision(3) << t
                  << std::setw(10) << std::setprecision(2) << speedup
                  << std::setw(13) << std::setprecision(2) << efficiency
                  << "   " << std::setprecision(8) << pi << "\n";
    }
    return 0;
}
