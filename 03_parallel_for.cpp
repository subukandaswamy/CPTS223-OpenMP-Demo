// parallel for: the loop iterations are split among the team.
#include <iostream>
#include <omp.h>

int main() {
    const int N = 16;
    int owner[N];                            // which thread ran iteration i

    #pragma omp parallel for
    for (int i = 0; i < N; i++) {            // i is private to each thread
        owner[i] = omp_get_thread_num();
    }

    // Printed after the loop, by one thread, so the lines stay in order.
    for (int i = 0; i < N; i++) {
        std::cout << "i = " << i << "  ran on thread " << owner[i] << std::endl;
    }
    return 0;
}
