#include <algorithm>
#include <chrono>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <optional>
#include <sstream>
#include <string>
#include <tuple>

using BenchmarkResult =
    std::tuple<double, double,
               double>;  // min_time, max_time, avg_time (in milliseconds)

class Benchmarker {
 public:
  // Run a function multiple times and return timing statistics
  template <typename Func>
  static BenchmarkResult benchmark(Func function, int iterations = 1000) {
    double min_time = std::numeric_limits<double>::max();
    double max_time = 0.0;
    double total_time = 0.0;

    for (int i = 0; i < iterations; ++i) {
      auto start = std::chrono::high_resolution_clock::now();
      function();
      auto end = std::chrono::high_resolution_clock::now();

      auto duration =
          std::chrono::duration_cast<std::chrono::microseconds>(end - start);
      double time_ms = duration.count() / 1000.0;

      min_time = std::min(min_time, time_ms);
      max_time = std::max(max_time, time_ms);
      total_time += time_ms;
    }

    double avg_time = total_time / iterations;
    return std::make_tuple(min_time, max_time, avg_time);
  }

  // Format benchmark results as a string
  static std::string format_results(const BenchmarkResult& results) {
    double min_time = std::get<0>(results);
    double max_time = std::get<1>(results);
    double avg_time = std::get<2>(results);

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(4);
    oss << "Min: " << min_time << "ms, "
        << "Max: " << max_time << "ms, "
        << "Avg: " << avg_time << "ms";
    return oss.str();
  }

  // Compare two benchmark results - returns optional<string> with comparison
  static std::optional<std::string> compare_results(
      const BenchmarkResult& result1, const BenchmarkResult& result2,
      const std::string& name1 = "Function 1",
      const std::string& name2 = "Function 2") {
    double avg1 = std::get<2>(result1);
    double avg2 = std::get<2>(result2);

    if (avg1 == 0.0 && avg2 == 0.0) {
      return std::nullopt;
    }

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);

    if (avg1 < avg2) {
      double speedup = avg2 / avg1;
      oss << name1 << " is " << speedup << "x faster than " << name2;
    } else if (avg2 < avg1) {
      double speedup = avg1 / avg2;
      oss << name2 << " is " << speedup << "x faster than " << name1;
    } else {
      oss << name1 << " and " << name2 << " have equal performance";
    }

    return oss.str();
  }
};

int main() {
  // Test functions
  auto fast_function = []() {
    int sum = 0;
    for (int i = 0; i < 100; ++i) sum += i;
    return sum;
  };

  auto slow_function = []() {
    int sum = 0;
    for (int i = 0; i < 10000; ++i) sum += i;
    return sum;
  };

  auto fast_results = Benchmarker::benchmark(fast_function, 1000);
  auto slow_results = Benchmarker::benchmark(slow_function, 100);

  std::cout << "Fast function: " << Benchmarker::format_results(fast_results)
            << std::endl;
  std::cout << "Slow function: " << Benchmarker::format_results(slow_results)
            << std::endl;

  auto comparison =
      Benchmarker::compare_results(fast_results, slow_results, "Fast", "Slow");
  if (comparison) {
    std::cout << *comparison << std::endl;
  }

  return 0;
}