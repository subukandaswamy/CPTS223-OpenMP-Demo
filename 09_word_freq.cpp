// Word frequency with unordered_map, three versions:
//   1. sequential
//   2. one shared map, protected by a lock
//   3. one map per thread, merged at the end
// Versions 2 and 3 run with 1, 2 and 4 threads. Times for versions 1 and 3 are the best of 3 runs.
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <unordered_map>
#include <omp.h>

using Counts = std::unordered_map<std::string, int>;

// Makes a long text of words from a small vocabulary, some words far more common than others.
std::vector<std::string> make_words(long count) {
    std::vector<std::string> words;
    words.reserve(count);
    unsigned long seed = 223;
    for (long i = 0; i < count; i++) {
        seed = seed * 6364136223846793005UL + 1442695040888963407UL;
        unsigned long r = (seed >> 33) % 1000;
        unsigned long id = (r * r) / 200;    // small ids come up more often
        words.push_back("word" + std::to_string(id));
    }
    return words;
}

Counts sequential(const std::vector<std::string>& words) {
    Counts count;
    for (long i = 0; i < (long)words.size(); i++) {
        count[words[i]]++;
    }
    return count;
}

Counts shared_map_with_lock(const std::vector<std::string>& words, int p) {
    Counts count;
    omp_lock_t lock;
    omp_init_lock(&lock);
    #pragma omp parallel for num_threads(p)
    for (long i = 0; i < (long)words.size(); i++) {
        omp_set_lock(&lock);                       // wait, then take the lock
        count[words[i]]++;
        omp_unset_lock(&lock);                     // give it back
    }
    omp_destroy_lock(&lock);
    return count;
}

Counts map_per_thread(const std::vector<std::string>& words, int p) {
    Counts total;
    #pragma omp parallel num_threads(p)
    {
        Counts local;                              // private: declared inside the block
        #pragma omp for
        for (long i = 0; i < (long)words.size(); i++) {
            local[words[i]]++;                     // no sharing, no lock
        }
        #pragma omp critical
        for (const auto& [word, n] : local) {      // merge: one thread at a time
            total[word] += n;
        }
    }
    return total;
}

template <typename F>
double best_of(int runs, F run, Counts& result) {
    double best = 1e9;
    for (int k = 0; k < runs; k++) {
        double start = omp_get_wtime();
        result = run();
        double t = omp_get_wtime() - start;
        if (t < best) best = t;
    }
    return best;
}

int main() {
    const long COUNT = 8000000;
    std::vector<std::string> words = make_words(COUNT);
    std::cout << "Words: " << COUNT << "   Cores: " << omp_get_num_procs() << "\n\n";
    std::cout << "version              threads   time (s)   speedup\n";

    Counts expected, got;
    double t_seq = best_of(3, [&] { return sequential(words); }, expected);
    std::cout << std::fixed << std::setprecision(3)
              << "sequential                 1   " << std::setw(8) << t_seq << "      1.00\n";

    bool all_same = true;
    const char* names[] = { "one map + lock    ", "one map per thread" };
    for (int v = 0; v < 2; v++) {
        for (int p = 1; p <= 4; p *= 2) {
            double t = (v == 0)
                ? best_of(1, [&] { return shared_map_with_lock(words, p); }, got)
                : best_of(3, [&] { return map_per_thread(words, p); }, got);
            all_same = all_same && (got == expected);
            std::cout << (p == 1 ? names[v] : "                  ")
                      << std::setw(10) << p << "   " << std::setw(8) << t
                      << std::setw(10) << std::setprecision(2) << t_seq / t
                      << std::setprecision(3) << "\n";
        }
    }
    std::cout << "\nSame counts in every version: " << (all_same ? "yes" : "no") << "\n";
    return 0;
}
