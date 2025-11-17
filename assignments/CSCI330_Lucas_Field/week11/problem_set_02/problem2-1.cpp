#include <cassert>
#include <iostream>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <variant>

using ConfigValue = std::variant<int, double, std::string, bool>;

class ConfigParser {
 private:
  std::map<std::string, std::string> raw_data;

 public:
  ConfigParser(const std::map<std::string, std::string>& data)
      : raw_data(data) {}

  // Get a configuration value, attempting to parse it as the requested type
  template <typename T>
  std::optional<T> get_value(const std::string& key);

  // Get a value with a default fallback
  template <typename T>
  T get_value_or(const std::string& key, const T& default_value) {
    auto result = get_value<T>(key);
    if (result.has_value()) {
      return result.value();
    }
    return default_value;
  }

  // Get all configuration as a map of ConfigValues
  std::map<std::string, ConfigValue> get_all_parsed();
};

// get_value(int)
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

// get_value(double)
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

// get_value(string)
template <>
std::optional<std::string> ConfigParser::get_value<std::string>(
    const std::string& key) {
  auto it = raw_data.find(key);
  if (it == raw_data.end()) {
    return std::nullopt;
  }
  return it->second;
}

// get_value(bool)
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

std::map<std::string, ConfigValue> ConfigParser::get_all_parsed() {
  std::map<std::string, ConfigValue> result;

  for (const auto& [key, value] : raw_data) {
    // Try parsing as int first
    auto int_val = get_value<int>(key);
    if (int_val.has_value()) {
      result[key] = int_val.value();
      continue;
    }

    // Try parsing as double
    auto double_val = get_value<double>(key);
    if (double_val.has_value()) {
      result[key] = double_val.value();
      continue;
    }

    // Try parsing as bool
    auto bool_val = get_value<bool>(key);
    if (bool_val.has_value()) {
      result[key] = bool_val.value();
      continue;
    }

    // Default to string
    result[key] = value;
  }

  return result;
}

int main() {
  std::map<std::string, std::string> config_data = {
      {"port", "8080"},
      {"host", "localhost"},
      {"timeout", "30.5"},
      {"debug", "true"},
      {"invalid_number", "not_a_number"}};

  ConfigParser parser(config_data);

  // Should successfully parse
  assert(parser.get_value<int>("port") == 8080);
  assert(parser.get_value<std::string>("host") == "localhost");
  assert(parser.get_value<double>("timeout") == 30.5);

  // Should return nullopt for invalid parsing
  assert(!parser.get_value<int>("invalid_number").has_value());

  // Should use defaults
  assert(parser.get_value_or<int>("missing_key", 3000) == 3000);

  std::cout << "All config tests passed!" << std::endl;

  return 0;
}