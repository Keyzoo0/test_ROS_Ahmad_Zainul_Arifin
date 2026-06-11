CXX      := g++
CXXFLAGS := -std=c++14 -Wall -Wextra -O2

all: fibonacci_prima

fibonacci_prima: main.cpp fibonacci_prime.hpp
	$(CXX) $(CXXFLAGS) main.cpp -o $@

test_runner: test_fibonacci_prime.cpp fibonacci_prime.hpp
	$(CXX) $(CXXFLAGS) test_fibonacci_prime.cpp -o $@

test: test_runner
	./test_runner

clean:
	rm -f fibonacci_prima test_runner

.PHONY: all test clean
