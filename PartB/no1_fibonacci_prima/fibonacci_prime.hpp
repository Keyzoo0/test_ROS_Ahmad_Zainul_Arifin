#ifndef FIBONACCI_PRIME_HPP
#define FIBONACCI_PRIME_HPP

#include <cstdint>
#include <stdexcept>
#include <vector>

namespace fibprime {

// Generator deret Fibonacci: F1 = 1, F2 = 1, Fn = Fn-1 + Fn-2.
class FibonacciGenerator {
public:
  // F(93) adalah suku terakhir yang masih muat di uint64_t.
  static constexpr int kMaxOrder = 93;

  explicit FibonacciGenerator(int order) : order_(order) {
    if (order_ < 1 || order_ > kMaxOrder) {
      throw std::invalid_argument(
          "Urutan (n) harus berada pada rentang 1.." +
          std::to_string(kMaxOrder));
    }
  }

  std::vector<std::uint64_t> generate() const {
    std::vector<std::uint64_t> sequence;
    sequence.reserve(order_);
    std::uint64_t prev = 0, curr = 1;
    for (int i = 0; i < order_; ++i) {
      sequence.push_back(curr);
      const std::uint64_t next = prev + curr;
      prev = curr;
      curr = next;
    }
    return sequence;
  }

private:
  int order_;
};

// Pengecek bilangan prima dengan trial division 6k +/- 1.
class PrimeChecker {
public:
  bool isPrime(std::uint64_t value) const {
    if (value < 2) return false;
    if (value < 4) return true;  // 2 dan 3
    if (value % 2 == 0 || value % 3 == 0) return false;
    for (std::uint64_t i = 5; i * i <= value; i += 6) {
      if (value % i == 0 || value % (i + 2) == 0) return false;
    }
    return true;
  }
};

// Menggabungkan generator dan checker (komposisi) untuk mencari
// bilangan prima di dalam deret Fibonacci hingga urutan ke-n.
class FibonacciPrimeFinder {
public:
  explicit FibonacciPrimeFinder(int order) : generator_(order) {}

  std::vector<std::uint64_t> findPrimes() const {
    std::vector<std::uint64_t> primes;
    for (const std::uint64_t value : generator_.generate()) {
      if (checker_.isPrime(value)) {
        primes.push_back(value);
      }
    }
    return primes;
  }

  std::size_t countPrimes() const { return findPrimes().size(); }

private:
  FibonacciGenerator generator_;
  PrimeChecker checker_;
};

}  // namespace fibprime

#endif  // FIBONACCI_PRIME_HPP
