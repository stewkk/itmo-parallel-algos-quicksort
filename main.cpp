#include <chrono>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <vector>

#include "quicksort.hpp"

int main() {
  using Clock = std::chrono::steady_clock;
  using Milliseconds = std::chrono::duration<double, std::milli>;
  constexpr int runs = 5;
  Milliseconds sequential_total{};
  Milliseconds parallel_total{};

  std::mt19937 input_rng(42);
  std::uniform_int_distribution<int32_t> distribution(std::numeric_limits<int32_t>::min(), std::numeric_limits<int32_t>::max());

  std::vector<std::int32_t> data(100000000);
  for (auto &value : data) {
    value = distribution(input_rng);
  }
  for (int it = 0; it < runs; it++) {
    auto copy1 = data;
    auto copy2 = data;

    auto sequential_start = Clock::now();
    QuicksortSequential(copy1);
    const Milliseconds sequential_time = Clock::now() - sequential_start;

    auto parallel_start = Clock::now();
    QuicksortParallel(copy2);
    const Milliseconds parallel_time = Clock::now() - parallel_start;

    sequential_total += sequential_time;
    parallel_total += parallel_time;
    std::cout << "Run " << it + 1 << ": sequential " << sequential_time.count()
              << " ms, parallel " << parallel_time.count() << " ms\n";
  }

  std::cout << "Average: sequential " << sequential_total.count() / runs
            << " ms, parallel " << parallel_total.count() / runs << " ms\n";
}
