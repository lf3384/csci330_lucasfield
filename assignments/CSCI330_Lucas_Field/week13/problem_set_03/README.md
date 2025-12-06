1. Problem 3-1
Starter Code
```cpp
#include <vector>
#include <iostream>

// TODO: Implement this function using iterators
template<typename Container, typename T>
bool contains(const Container& container, const T& value) {
    // Return true if container contains value, false otherwise
    // Hint: Use iterators to search through the container
}

// TODO: Implement this function using iterators
template<typename Container, typename T>
size_t count_occurrences(const Container& container, const T& value) {
    // Count how many times value appears in container
    // Use iterators to traverse and count
}

// TODO: Implement this function using iterators
template<typename Container>
void print_reverse(const Container& container) {
    // Print container elements in reverse order
    // Hint: Some containers support reverse iterators (rbegin, rend)
}

int main() {
    std::vector<int> data{1, 3, 7, 3, 9, 3, 5};

    // Test your functions
    std::cout << "Contains 7: " << contains(data, 7) << "\n";
    std::cout << "Contains 4: " << contains(data, 4) << "\n";
    std::cout << "Count of 3: " << count_occurrences(data, 3) << "\n";
    std::cout << "Reverse: ";
    print_reverse(data);
    std::cout << "\n";

    return 0;
}
```
Implemented
Check if container has a value
```cpp
// Function 1: Check if container contains a value
template<typename Container, typename T>
bool contains(const Container& container, const T& value) {
    for(auto it = container.begin(); it != container.end(); ++it) {
        if(*it == value) {
            return true;
        }
    }
    return false;
}
```
Count occurences
```cpp
// Function 2: Count occurrences of a value
template<typename Container, typename T>
size_t count_occurrences(const Container& container, const T& value) {
    size_t count = 0;
    for(auto it = container.begin(); it != container.end(); ++it) {
        if(*it == value) {
            count++;
        }
    }
    return count;
}
```
Print container reversed
```cpp
// Function 3: Print container in reverse
template<typename Container>
void print_reverse(const Container& container) {
    for(auto it = container.rbegin(); it != container.rend(); ++it) {
        std::cout << *it << " ";
    }
}
```
Test with main'
```cpp
int main() {
    std::vector<int> data{1, 3, 7, 3, 9, 3, 5};

    // Test your functions
    std::cout << "Contains 7: " << contains(data, 7) << "\n";
    std::cout << "Contains 4: " << contains(data, 4) << "\n";
    std::cout << "Count of 3: " << count_occurrences(data, 3) << "\n";
    std::cout << "Reverse: ";
    print_reverse(data);
    std::cout << "\n";

    return 0;
}
```
Output
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Luc
as_Field/week13/problem_set_03$ ./test
Contains 7: 1
Contains 4: 0
Count of 3: 3
Reverse: 5 3 9 3 7 3 1
```

2. Problem 3-2
Starter Code
```cpp
#include <vector>
#include <iostream>


int main() {
    std::vector<int> numbers{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // BUGGY CODE - Don't run this as-is!
    // for(auto it = numbers.begin(); it != numbers.end(); ++it) {
    //     if(*it % 2 == 0) {
    //         numbers.erase(it);  // This invalidates the iterator!
    //     }
    // }

    // TODO: Fix the above code to safely remove even numbers
    // Hint: erase() returns an iterator to the next element



    std::cout << "Odd numbers remaining: ";
    for(const auto& num : numbers) {
        std::cout << num << " ";
    }
    std::cout << "\n";

    return 0;
}
```
Bugs Fixed:
Implemented erase()
```cpp
    {
        std::vector<int> numbers{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

        for(auto it = numbers.begin(); it != numbers.end(); ) {
            if(*it % 2 == 0) {
                it = numbers.erase(it);  // erase returns next iterator
            } else {
                ++it;
            }
        }

   ....
    }
```
Output
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Luc
as_Field/week13/problem_set_03$ ./test
Odd numbers remaining: 1 3 5 7 9
```

3. Problem 3-3
Starter Code
```cpp
#include <vector>
#include <iostream>
#include <string>

struct Student {
    std::string name;
    std::vector<double> grades;

    // TODO: Add a method to calculate average grade using iterators
    double calculate_average() const {
        // Use iterators to sum grades and return average
    }
};

int main() {
    std::vector<Student> class_roster{
        {"Alice", {85.0, 92.0, 78.0, 95.0}},
        {"Bob", {88.0, 76.0, 92.0, 85.0}},
        {"Charlie", {92.0, 88.0, 95.0, 90.0}}
    };

    // TODO: Using iterators and/or range-based for loops:
    // 1. Print each student's name and average grade
    // 2. Find the student with the highest average
    // 3. Count how many students have an average above 85.0

    return 0;
}
```
Implemented:
Complete Student struct
```cpp
struct Student {
  std::string name;
  std::vector<double> grades;

  // Calculate average grade using iterators
  double calculate_average() const {
    if (grades.empty()) {
      return 0.0;
    }

    double sum = 0.0;
    for (const auto& grade : grades) {
      sum += grade;
    }

    return sum / grades.size();
  }
};
```
Print student averages
```cpp
std::cout << "Student Averages:\n";
  std::cout << "================\n";
  for (const auto& student : class_roster) {
    std::cout << student.name << ": " << student.calculate_average() << "\n";
  }
  std::cout << "\n";
  ```
Find student with the highest average
```cpp
  if (!class_roster.empty()) {
    auto best_student = class_roster.begin();

    for (auto it = class_roster.begin(); it != class_roster.end(); ++it) {
      if (it->calculate_average() > best_student->calculate_average()) {
        best_student = it;
      }
    }

    std::cout << "Highest average: " << best_student->name << " with "
              << best_student->calculate_average() << "\n\n";
  }
```

Above 85 average
```cpp
  int count_above_85 = 0;
  for (const auto& student : class_roster) {
    if (student.calculate_average() > 85.0) {
      count_above_85++;
    }
  }

  std::cout << "Students with average > 85.0: " << count_above_85 << "\n";
```

Output
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Luc
as_Field/week13/problem_set_03$ ./test
Student Averages:
================
Alice: 87.50
Bob: 85.25
Charlie: 91.25

Highest average: Charlie with 91.25

Students with average > 85.0: 3
```