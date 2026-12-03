// Word frequency with unordered_map, two versions: sequential and parallel.
// Parallel: each thread counts its share of the words into its own private map,
// then the private maps are merged into one, one thread at a time.
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <unordered_map>
#include <omp.h>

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

int main() {
    const long COUNT = 8000000;
    std::vector<std::string> words = make_words(COUNT);
    std::cout << "Words: " << COUNT << "   Threads: " << omp_get_max_threads() << "\n\n";

    // Sequential
    double start = omp_get_wtime();
    std::unordered_map<std::string, int> seq;
    for (long i = 0; i < COUNT; i++) {
        seq[words[i]]++;
    }
    double t_seq = omp_get_wtime() - start;

    // Parallel
    start = omp_get_wtime();
    std::unordered_map<std::string, int> total;
    #pragma omp parallel
    {
        std::unordered_map<std::string, int> local;   // private: declared inside the block

        #pragma omp for
        for (long i = 0; i < COUNT; i++) {
            local[words[i]]++;                         // no sharing, no race
        }

        #pragma omp critical
        {
            for (const auto& [word, n] : local) {      // merge: one thread at a time
                total[word] += n;
            }
        }
    }
    double t_par = omp_get_wtime() - start;

    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Sequential: " << t_seq << " s, " << seq.size() << " distinct words\n";
    std::cout << "Parallel:   " << t_par << " s, " << total.size() << " distinct words\n";
    std::cout << "Speedup:    " << std::setprecision(2) << t_seq / t_par << "\n";
    std::cout << "Same counts: " << (seq == total ? "yes" : "no") << "\n";
    std::cout << "word0 appears " << total["word0"] << " times\n";
    return 0;
}
