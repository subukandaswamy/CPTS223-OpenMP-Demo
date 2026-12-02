// Four threads, created and joined by hand with std::thread.
#include <iostream>
#include <thread>

int main() {
    std::thread threads[4];

    // Fork: each new thread runs the lambda with its own copy of i.
    for (int i = 0; i < 4; i++) {
        threads[i] = std::thread([i]() {
            long work = 0;
            for (long k = 0; k < 20000000; k++) work += k;   // some work before printing
            std::cout << "Hello from thread " << i << std::endl;
        });
    }

    // Join: main waits here until every thread has finished.
    for (auto& t : threads) {
        t.join();
    }

    std::cout << "All threads done" << std::endl;
    return 0;
}
