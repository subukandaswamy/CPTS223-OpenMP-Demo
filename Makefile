CXX       = g++
CXXFLAGS  = -std=c++17 -Wall -O0 -fopenmp -pthread
FASTFLAGS = -std=c++17 -Wall -O2 -fopenmp -pthread

# Built with -O0 so the race in 04_race stays visible
PROGRAMS = 01_hello_threads 02_hello_omp 03_parallel_for 04_race 05_fixed

# Timing demos: built with -O2, since speed is what they measure
TIMED = 06_reduction 07_schedule 08_speedup 09_word_freq

all: $(PROGRAMS) $(TIMED)

%: %.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

$(TIMED): %: %.cpp
	$(CXX) $(FASTFLAGS) $< -o $@

clean:
	rm -f $(PROGRAMS) $(TIMED)

.PHONY: all clean
