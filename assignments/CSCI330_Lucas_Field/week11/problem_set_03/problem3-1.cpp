#include <algorithm>
#include <cassert>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <tuple>
#include <variant>
#include <vector>

// Data structures
using DataPoint = std::variant<int, double, std::string>;
using ProcessingResult =
    std::tuple<size_t, size_t,
               double>;  // processed_count, error_count, processing_time_ms
using DataSummary = std::tuple<std::optional<double>, std::optional<double>,
                               size_t>;  // min, max, count

// Helper class for timing operations
class TimedOperation {
 private:
  std::chrono::steady_clock::time_point start_time;
  std::string operation_name;

 public:
  TimedOperation(const std::string& name)
      : start_time(std::chrono::steady_clock::now()), operation_name(name) {}

  ~TimedOperation() {
    double elapsed = elapsed_ms();
    std::cout << operation_name << " completed in " << std::fixed
              << std::setprecision(2) << elapsed << " ms" << std::endl;
  }

  double elapsed_ms() const {
    auto end_time = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(
        end_time - start_time);
    return duration.count() / 1000.0;
  }
};

class DataAnalyzer {
 private:
  std::vector<DataPoint> data;

 public:
  // Load data from different sources
  void add_data_point(const DataPoint& point) { data.push_back(point); }

  void load_from_strings(const std::vector<std::string>& raw_data) {
    TimedOperation timer("Data loading");

    for (const auto& str : raw_data) {
      // Try to parse as int first
      try {
        size_t pos;
        int int_val = std::stoi(str, &pos);
        // Check if the entire string was consumed (no decimals)
        if (pos == str.length()) {
          data.push_back(int_val);
          continue;
        }
      } catch (...) {
        // Not an int, continue to next type
      }

      // Try to parse as double
      try {
        size_t pos;
        double double_val = std::stod(str, &pos);
        if (pos == str.length()) {
          data.push_back(double_val);
          continue;
        }
      } catch (...) {
        // Not a double, continue to next type
      }

      // Default to string
      data.push_back(str);
    }
  }

  // Process data with error handling and timing
  ProcessingResult process_data() {
    auto start = std::chrono::steady_clock::now();

    size_t processed_count = 0;
    size_t error_count = 0;

    for (const auto& point : data) {
      try {
        // Visit each data point to "process" it
        std::visit(
            [](auto&& value) {
              // Dummy processing - just access the value
              (void)value;
            },
            point);
        processed_count++;
      } catch (...) {
        error_count++;
      }
    }

    auto end = std::chrono::steady_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    double time_ms = duration.count() / 1000.0;

    return std::make_tuple(processed_count, error_count, time_ms);
  }

  // Calculate statistics for numeric data only
  DataSummary calculate_numeric_summary() {
    TimedOperation timer("Numeric summary calculation");

    std::optional<double> min_val;
    std::optional<double> max_val;
    size_t numeric_count = 0;

    for (const auto& point : data) {
      std::visit(
          [&](auto&& value) {
            using T = std::decay_t<decltype(value)>;

            if constexpr (std::is_same_v<T, int> || std::is_same_v<T, double>) {
              double num_value = static_cast<double>(value);

              if (!min_val.has_value() || num_value < *min_val) {
                min_val = num_value;
              }
              if (!max_val.has_value() || num_value > *max_val) {
                max_val = num_value;
              }
              numeric_count++;
            }
          },
          point);
    }

    return std::make_tuple(min_val, max_val, numeric_count);
  }

  // Get data points of a specific type
  template <typename T>
  std::vector<T> get_data_of_type() {
    std::vector<T> result;

    for (const auto& point : data) {
      if (std::holds_alternative<T>(point)) {
        result.push_back(std::get<T>(point));
      }
    }

    return result;
  }

  // Export results with timing information
  std::optional<std::string> export_summary() {
    if (data.empty()) {
      return std::nullopt;
    }

    auto [min_val, max_val, numeric_count] = calculate_numeric_summary();
    auto strings = get_data_of_type<std::string>();
    auto [processed, errors, time_ms] = process_data();

    std::ostringstream oss;
    oss << "Data Analysis Summary\n";
    oss << "====================\n";
    oss << "Total data points: " << data.size() << "\n";
    oss << "Numeric values: " << numeric_count;

    if (min_val.has_value() && max_val.has_value()) {
      oss << " (min: " << *min_val << ", max: " << *max_val << ")";
    }
    oss << "\n";

    oss << "String values: " << strings.size() << "\n";
    oss << std::fixed << std::setprecision(2);
    oss << "Processing time: " << time_ms << " ms\n";

    return oss.str();
  }
};

int main() {
  DataAnalyzer analyzer;

  // Load mixed data
  std::vector<std::string> raw_data = {
      "42",           // int
      "3.14159",      // double
      "hello",        // string
      "99",           // int
      "2.71828",      // double
      "invalid_num",  // string (not convertible to number)
      "world"         // string
  };

  analyzer.load_from_strings(raw_data);

  // Process and analyze
  auto [processed, errors, time_ms] = analyzer.process_data();
  auto [min_val, max_val, numeric_count] = analyzer.calculate_numeric_summary();

  // Verify results
  assert(processed == 7);  // All items processed
  assert(errors ==
         0);  // No processing errors (conversion errors handled gracefully)
  assert(time_ms >= 0);  // Some time elapsed (changed > to >= for fast systems)

  assert(min_val.has_value() && *min_val == 2.71828);  // Min of numeric values
  assert(max_val.has_value() && *max_val == 99);       // Max of numeric values
  assert(numeric_count == 4);  // 42, 3.14159, 99, 2.71828

  // Test type filtering
  auto strings = analyzer.get_data_of_type<std::string>();
  assert(strings.size() == 3);  // "hello", "invalid_num", "world"

  // Export summary
  auto summary = analyzer.export_summary();
  assert(summary.has_value());

  std::cout << "\n" << *summary << std::endl;
  std::cout << "All tests passed!" << std::endl;

  return 0;
}