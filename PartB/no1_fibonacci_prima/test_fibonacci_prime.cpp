// Unit test sederhana tanpa dependensi eksternal (assert-based).
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

#include "fibonacci_prime.hpp"

using fibprime::FibonacciGenerator;
using fibprime::FibonacciPrimeFinder;
using fibprime::PrimeChecker;

static void testFibonacciGenerator() {
  const std::vector<std::uint64_t> expected = {1, 1, 2, 3, 5, 8, 13, 21, 34, 55};
  assert(FibonacciGenerator(10).generate() == expected);
  assert(FibonacciGenerator(1).generate() == std::vector<std::uint64_t>{1});

  // Validasi rentang masukan.
  bool thrown = false;
  try {
    FibonacciGenerator invalid(0);
  } catch (const std::invalid_argument&) {
    thrown = true;
  }
  assert(thrown);

  thrown = false;
  try {
    FibonacciGenerator invalid(94);
  } catch (const std::invalid_argument&) {
    thrown = true;
  }
  assert(thrown);
  std::cout << "[PASS] FibonacciGenerator\n";
}

static void testPrimeChecker() {
  PrimeChecker checker;
  assert(!checker.isPrime(0));
  assert(!checker.isPrime(1));
  assert(checker.isPrime(2));
  assert(checker.isPrime(3));
  assert(!checker.isPrime(4));
  assert(checker.isPrime(5));
  assert(!checker.isPrime(21));
  assert(checker.isPrime(89));
  assert(checker.isPrime(233));
  assert(!checker.isPrime(987));
  assert(checker.isPrime(99194853094755497ULL));  // F(83), prima besar
  std::cout << "[PASS] PrimeChecker\n";
}

static void testFibonacciPrimeFinder() {
  // 10 suku pertama: 1 1 2 3 5 8 13 21 34 55 -> prima: 2 3 5 13
  const std::vector<std::uint64_t> expected = {2, 3, 5, 13};
  FibonacciPrimeFinder finder(10);
  assert(finder.findPrimes() == expected);
  assert(finder.countPrimes() == 4);

  // n = 1 -> deret {1}, tidak ada prima.
  assert(FibonacciPrimeFinder(1).countPrimes() == 0);

  // n = 20 -> prima: 2 3 5 13 89 233 1597 -> 7 buah.
  assert(FibonacciPrimeFinder(20).countPrimes() == 7);
  std::cout << "[PASS] FibonacciPrimeFinder\n";
}

int main() {
  testFibonacciGenerator();
  testPrimeChecker();
  testFibonacciPrimeFinder();
  std::cout << "Semua unit test LULUS.\n";
  return 0;
}
