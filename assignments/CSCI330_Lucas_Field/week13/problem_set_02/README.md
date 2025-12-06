1. Problem 2-1
Starter Code
```cpp
#include <vector>
#include <iostream>
#include <string>

void old_style_examples() {
    std::vector<double> grades{85.5, 92.0, 78.5, 96.0, 88.5};

    // Old style 1: Index-based
    std::cout << "Grades: ";
    for(size_t i = 0; i < grades.size(); ++i) {
        std::cout << grades[i] << " ";
    }
    std::cout << "\n";

    // Old style 2: Iterator-based
    double total = 0.0;
    for(auto it = grades.begin(); it != grades.end(); ++it) {
        total += *it;
    }
    std::cout << "Average: " << total / grades.size() << "\n";
}

int main() {
    // TODO: Rewrite the above function using range-based for loops
    // Name your new function: modern_style_examples()

    old_style_examples();
    // modern_style_examples();  // Uncomment when ready

    return 0;
}
```

Implemented:
modern_style_examples()
```cpp
void modern_style_examples() {
  std::vector<double> grades{85.5, 92.0, 78.5, 96.0, 88.5};

  // Modern style 1: Range-based for (read-only)
  std::cout << "Grades: ";
  for (const auto& grade : grades) {
    std::cout << grade << " ";
  }
  std::cout << "\n";

  // Modern style 2: Range-based for with accumulation
  double total = 0.0;
  for (const auto& grade : grades) {
    total += grade;
  }
  std::cout << "Average: " << total / grades.size() << "\n";
}
```
Test with main
```cpp
int main() {
  std::cout << "=== Old Style ===\n";
  old_style_examples();

  std::cout << "\n=== Modern Style ===\n";
  modern_style_examples();

  return 0;
}
```
Output
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Luc
as_Field/week13/problem_set_02$ ./test
=== Old Style ===
Grades: 85.5 92 78.5 96 88.5
Average: 88.1

=== Modern Style ===
Grades: 85.5 92 78.5 96 88.5
Average: 88.1
```
2. Problem 2-2
Starter Code
```cpp
#include <vector>
#include <iostream>
#include <string>

int main() {
    // Task 1: Double all numbers
    std::vector<int> numbers{1, 2, 3, 4, 5};
    // TODO: Use range-based for to double each number

    // Task 2: Convert strings to uppercase (first character only)
    std::vector<std::string> words{"hello", "world", "cpp", "iterators"};
    // TODO: Use range-based for to capitalize first letter of each word

    // Task 3: Count positive numbers
    std::vector<int> mixed{-5, 3, -1, 8, 0, -2, 7};
    int positive_count = 0;
    // TODO: Use range-based for to count positive numbers

    // Print results to verify
    std::cout << "Doubled numbers: ";
    for(const auto& num : numbers) {
        std::cout << num << " ";
    }
    std::cout << "\n";

    return 0;
}
```
Implemented:
Double numbers
```cpp
    // Task 1: Double all numbers
    std::vector<int> numbers{1, 2, 3, 4, 5};
    for(auto& num : numbers) {
        num *= 2;
    }
```
Convert strings
```cpp
    // Task 2: Convert strings to uppercase (first character only)
    std::vector<std::string> words{"hello", "world", "cpp", "iterators"};
    for(auto& word : words) {
        if(!word.empty()) {
            word[0] = toupper(word[0]);
        }
    }
```
Count positives
```cpp
    // Task 3: Count positive numbers
    std::vector<int> mixed{-5, 3, -1, 8, 0, -2, 7};
    int positive_count = 0;
    for(const auto& num : mixed) {
        if(num > 0) {
            positive_count++;
        }
    }
```
Print results
```cpp
    // Print results to verify
    std::cout << "Doubled numbers: ";
    for(const auto& num : numbers) {
        std::cout << num << " ";
    }
    std::cout << "\n";

    std::cout << "Capitalized words: ";
    for(const auto& word : words) {
        std::cout << word << " ";
    }
    std::cout << "\n";

    std::cout << "Positive count: " << positive_count << "\n";

    return 0;
```
Output
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Luc
as_Field/week13/problem_set_02$ ./test
Doubled numbers: 2 4 6 8 10
Capitalized words: Hello World Cpp Iterators
Positive count: 3
```

3. Problem 2-3
Starter Code
```cpp
#include <vector>
#include <iostream>
#include <string>

int main() {
    std::vector<std::string> names{"Alice", "Bob", "Charlie", "Diana"};

    // Scenario 1: Just reading/printing (most efficient?)
    std::cout << "Names: ";
    for(_______ name : names) {  // Fill in the blank
        std::cout << name << " ";
    }
    std::cout << "\n";

    // Scenario 2: Modifying each element
    std::cout << "Adding exclamation marks:\n";
    for(_______ name : names) {  // Fill in the blank
        name += "!";
        std::cout << name << "\n";
    }

    // Scenario 3: Expensive copy objects (what if names were large objects?)
    std::cout << "Efficient reading:\n";
    for(_______ name : names) {  // Fill in the blank
        std::cout << "Hello, " << name << "\n";
    }

    return 0;
}
```
Implemented:
Filled in blanks
```cpp
int main() {
    std::vector<std::string> names{"Alice", "Bob", "Charlie", "Diana"};

    // Scenario 1: Just reading/printing (most efficient?)
    std::cout << "Names: ";
    for(const auto& name : names) {
        std::cout << name << " ";
    }
    std::cout << "\n";

    // Scenario 2: Modifying each element
    std::cout << "Adding exclamation marks:\n";
    for(auto& name : names) {
        name += "!";
        std::cout << name << "\n";
    }

    // Scenario 3: Expensive copy objects (what if names were large objects?)
    std::cout << "Efficient reading:\n";
    for(const auto& name : names) {
        std::cout << "Hello, " << name << "\n";
    }

    return 0;
}
```

Output
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Luc
as_Field/week13/problem_set_02$ ./test
Names: Alice Bob Charlie Diana
Adding exclamation marks:
Alice!
Bob!
Charlie!
Diana!
Efficient reading:
Hello, Alice!
Hello, Bob!
Hello, Charlie!
Hello, Diana!
```
