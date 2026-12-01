CXX      = g++
CXXFLAGS = -std=c++17 -Wall -O0 -fopenmp -pthread

PROGRAMS = 01_hello_threads 02_hello_omp 03_parallel_for 04_race 05_fixed

all: $(PROGRAMS)

%: %.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f $(PROGRAMS)

.PHONY: all clean
