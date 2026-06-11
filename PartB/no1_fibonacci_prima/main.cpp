#include <iostream>
#include <string>

#include "fibonacci_prime.hpp"

int main(int argc, char** argv) {
  int n = 0;
  if (argc > 1) {
    n = std::stoi(argv[1]);
  } else {
    std::cout << "Masukkan urutan deret Fibonacci (n): ";
    std::cin >> n;
  }

  try {
    fibprime::FibonacciGenerator generator(n);
    fibprime::FibonacciPrimeFinder finder(n);

    std::cout << "Deret Fibonacci hingga urutan ke-" << n << ":\n  ";
    for (const auto value : generator.generate()) {
      std::cout << value << ' ';
    }
    std::cout << '\n';

    const auto primes = finder.findPrimes();
    std::cout << "Bilangan prima pada deret tersebut:\n  ";
    if (primes.empty()) {
      std::cout << "(tidak ada)";
    } else {
      for (const auto value : primes) {
        std::cout << value << ' ';
      }
    }
    std::cout << '\n';
    std::cout << "Banyak bilangan prima: " << primes.size() << '\n';
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }
  return 0;
}
