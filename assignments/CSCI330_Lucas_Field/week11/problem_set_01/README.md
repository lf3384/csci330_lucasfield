1. Problem 1-1:
Starter Code
```cpp
class SafeStringProcessor {
public:
    // Returns the character at index, or nullopt if index is invalid
    static std::optional<char> char_at(const std::string& str, size_t index);

    // Finds the first occurrence of a character, returns its index or nullopt
    static std::optional<size_t> find_char(const std::string& str, char c);

    // Converts string to integer, returns nullopt if conversion fails
    static std::optional<int> to_int(const std::string& str);
};
```
Implementation:
Include libraries:
```cpp
#include <optional>
#include <string>
#include <stdexcept>
#include <cassert>
#include <iostream>
```
Update the char_at() method
```cpp
  // Returns the character at index, or nullopt if index is invalid
  static std::optional<char> char_at(const std::string& str, size_t index) {
    if (index >= str.length()) {
      return std::nullopt;
    }
    return str[index];
  };
  ```

Update the find_char() method:
```cpp
  // Finds the first occurrence of a character, returns its index or nullopt
  static std::optional<size_t> find_char(const std::string& str, char c) {
    size_t pos = str.find(c);
    if (pos == std::string::npos) {
      return std::nullopt;
    }
    return pos;
  };
  ```
Update to_int() method:
```cpp
  // Converts string to integer, returns nullopt if conversion fails
  static std::optional<int> to_int(const std::string& str) {
    if (str.empty()) {
      return std::nullopt;
    }
    try {
      int result = std::stoi(str);
      return result;
    } catch (const std::invalid_argument&) {
      return std::nullopt;
    } catch (const std::out_of_range&) {
      return std::nullopt;
    }
  }
};
```
Tests are successful
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week11/problem_set_01$ ./problem1-1
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week11/problem_set_01$ echo $?
0
```

2. Problem 1-2:
Starter Code:
```cpp
using DataValue = std::variant<int, double, std::string>;

class DataProcessor {
public:
    // Process a single data value and return a description string
    static std::string describe(const DataValue& data);

    // Calculate the "size" of the data (int->value, double->rounded, string->length)
    static int calculate_size(const DataValue& data);
};
```
Implementations:
Add Includes:
```cpp
#include <cassert>
#include <cmath>
#include <iostream>
#include <string>
#include <variant>
```
Add Desribe:
```cpp
static std::string describe(const DataValue& data) {
    return std::visit([](auto&& value) -> std::string {
        using T = std::decay_t<decltype(value)>;

        if constexpr (std::is_same_v<T, int>) {
            return "Integer: " + std::to_string(value);
        }
        else if constexpr (std::is_same_v<T, double>) {
            return "Double: " + std::to_string(value);
        }
        else if constexpr (std::is_same_v<T, std::string>) {
            return "String: " + value;
        }
    }, data);
}
```
Add calculate_size:
```cpp
static int calculate_size(const DataValue& data) {
    return std::visit([](auto&& value) -> int {
        using T = std::decay_t<decltype(value)>;

        if constexpr (std::is_same_v<T, int>) {
            return value;
        }
        else if constexpr (std::is_same_v<T, double>) {
            return static_cast<int>(std::round(value));
        }
        else if constexpr (std::is_same_v<T, std::string>) {
            return static_cast<int>(value.length());
        }
    }, data);
}
```

!!Compiled but error
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week11/problem_set_01$ ./problem1-2
problem1-2: problem1-2.cpp:52: int main(): Assertion `DataProcessor::describe(double_data) == "Double: 3.14159"' failed.
Aborted
```
FIXES:
Add Include
```cpp
#include <sstream>
```
Update describe:
```cpp
static std::string describe(const DataValue& data) {
    return std::visit([](auto&& value) -> std::string {
        using T = std::decay_t<decltype(value)>;

        if constexpr (std::is_same_v<T, int>) {
            return "Integer: " + std::to_string(value);
        }
        else if constexpr (std::is_same_v<T, double>) {
            std::ostringstream oss;
            oss << value;
            return "Double: " + oss.str();
        }
        else if constexpr (std::is_same_v<T, std::string>) {
            return "String: " + value;
        }
    }, data);
}
```

Now Code works:
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week11/problem_set_01$ echo $?
0
```

3. Problem 1-3
Starter Code:
```cpp
using StudentRecord = std::tuple<std::string, int, double>; // name, age, gpa

class StudentManager {
public:
    // Create a student record
    static StudentRecord create_student(const std::string& name, int age, double gpa);

    // Extract student information
    static std::string get_name(const StudentRecord& student);
    static int get_age(const StudentRecord& student);
    static double get_gpa(const StudentRecord& student);

    // Format student information as a string
    static std::string format_student(const StudentRecord& student);
};
```
Implementations:
Includes:
```cpp
#include <cassert>
#include <iostream>
#include <string>
#include <tuple>
#include <sstream>
```
create_student:
```cpp
 static StudentRecord create_student(const std::string& name, int age,
                                      double gpa) {
    return std::tuple(name, age, gpa);
  }
```
get_name:
```cpp
  static std::string get_name(const StudentRecord& student) {
    return std::get<0>(student);
  }
```

get_age:
```cpp
  static int get_age(const StudentRecord& student) {
    return std::get<1>(student);
  }
```
get_gpa:
```cpp
  static double get_gpa(const StudentRecord& student) {
    return std::get<2>(student);
  }
```
format_student:
```cpp
  static std::string format_student(const StudentRecord& student) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    oss << get_name(student) << " (" << get_age(student)
        << ") - GPA: " << get_gpa(student);
    return oss.str();
  }
```
ERROR:
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week11/problem_set_01$ ./problem1-3
problem1-3: problem1-3.cpp:46: int main(): Assertion `StudentManager::format_student(student) == "Alice Johnson (20) - GPA: 3.75"' failed.
Aborted
```output

Formatting issues in format_student, extra space before parentheses. Fixed, and works now.

Output:
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week11/problem_set_01$ ./problem1-3
All student tests passed!
```