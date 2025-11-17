1. Problem 2-1:
Starter Code:
```cpp
using ConfigValue = std::variant<int, double, std::string, bool>;

class ConfigParser {
private:
    std::map<std::string, std::string> raw_data;

public:
    ConfigParser(const std::map<std::string, std::string>& data) : raw_data(data) {}

    // Get a configuration value, attempting to parse it as the requested type
    template<typename T>
    std::optional<T> get_value(const std::string& key);

    // Get a value with a default fallback
    template<typename T>
    T get_value_or(const std::string& key, const T& default_value);

    // Get all configuration as a map of ConfigValues
    std::map<std::string, ConfigValue> get_all_parsed();
};
```
Implementations:
Includes:
```cpp
#include <cassert>
#include <iostream>
#include <map>
#include <optional>
#include <string>
#include <variant>
#include <stdexcept>
```
get_value specialization:
int
```cpp
template <>
std::optional<int> ConfigParser::get_value<int>(const std::string& key) {
  auto it = raw_data.find(key);
  if (it == raw_data.end()) {
    return std::nullopt;
  }
  try {
    return std::stoi(it->second);
  } catch (...) {
    return std::nullopt;
  }
}
```
double
```cpp
template <>
std::optional<double> ConfigParser::get_value<double>(const std::string& key) {
  auto it = raw_data.find(key);
  if (it == raw_data.end()) {
    return std::nullopt;
  }
  try {
    return std::stod(it->second);
  } catch (...) {
    return std::nullopt;
  }
}
```
string
```cpp
template <>
std::optional<std::string> ConfigParser::get_value<std::string>(
    const std::string& key) {
  auto it = raw_data.find(key);
  if (it == raw_data.end()) {
    return std::nullopt;
  }
  return it->second;
}
```
bool
```cpp
template <>
std::optional<bool> ConfigParser::get_value<bool>(const std::string& key) {
  auto it = raw_data.find(key);
  if (it == raw_data.end()) {
    return std::nullopt;
  }
  std::string value = it->second;
  if (value == "true" || value == "1") {
    return true;
  } else if (value == "false" || value == "0") {
    return false;
  }
  return std::nullopt;
}
```
get_all_parsed (all types implemented):
```cpp
std::map<std::string, ConfigValue> ConfigParser::get_all_parsed() {
  std::map<std::string, ConfigValue> result;

  for (const auto& [key, value] : raw_data) {
    //int
    auto int_val = get_value<int>(key);
    if (int_val.has_value()) {
      result[key] = int_val.value();
      continue;
    }

    //double
    auto double_val = get_value<double>(key);
    if (double_val.has_value()) {
      result[key] = double_val.value();
      continue;
    }

    //bool
    auto bool_val = get_value<bool>(key);
    if (bool_val.has_value()) {
      result[key] = bool_val.value();
      continue;
    }

    //string
    result[key] = value;
  }

  return result;
}
```
All tests pass
Output:
```cpp
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week11/problem_set_02$ ./problem2-1
All config tests passed!
```
2. Problem2-2
Starter Code:
```cpp
#include <chrono>
#include <functional>

using BenchmarkResult = std::tuple<double, double, double>; // min_time, max_time, avg_time (in milliseconds)

class Benchmarker {
public:
    // Run a function multiple times and return timing statistics
    template<typename Func>
    static BenchmarkResult benchmark(Func function, int iterations = 1000);

    // Format benchmark results as a string
    static std::string format_results(const BenchmarkResult& results);

    // Compare two benchmark results - returns optional<string> with comparison
    static std::optional<std::string> compare_results(
        const BenchmarkResult& result1,
        const BenchmarkResult& result2,
        const std::string& name1 = "Function 1",
        const std::string& name2 = "Function 2"
    );
};
```
Implementations:
Add all needed Includes
```cpp
#include <chrono>
#include <functional>
#include <iostream>
#include <string>
#include <optional>
#include <tuple>
#include <sstream>
#include <iomanip>
#include <limits>
```

Benchmark Function
```cpp
template<typename Func>
static BenchmarkResult benchmark(Func function, int iterations = 1000) {
    double min_time = std::numeric_limits<double>::max();
    double max_time = 0.0;
    double total_time = 0.0;

    for (int i = 0; i < iterations; ++i) {
        auto start = std::chrono::high_resolution_clock::now();
        function();
        auto end = std::chrono::high_resolution_clock::now();

        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        double time_ms = duration.count() / 1000.0;

        min_time = std::min(min_time, time_ms);
        max_time = std::max(max_time, time_ms);
        total_time += time_ms;
    }

    double avg_time = total_time / iterations;
    return std::make_tuple(min_time, max_time, avg_time);
}
```

format_results()
```cpp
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
```

compare_results()
```cpp
static std::optional<std::string> compare_results(
    const BenchmarkResult& result1,
    const BenchmarkResult& result2,
    const std::string& name1 = "Function 1",
    const std::string& name2 = "Function 2"
) {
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
```
Tests are successful
Output:
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week11/problem_set_02$ ./problem2-2
Fast function: Min: 0.0000ms, Max: 0.0100ms, Avg: 0.0000ms
Slow function: Min: 0.0350ms, Max: 0.0940ms, Avg: 0.0383ms
Fast is 3827.00x faster than Slow
```
