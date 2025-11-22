1. Problem 1-1:
Starter Code:
N/A

Implemented:
vector and store grades using push_back():
```cpp
#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::vector<double> grades;

    grades.push_back(85.5);
    grades.push_back(92.0);
    grades.push_back(78.5);
    grades.push_back(95.5);
    grades.push_back(88.0);
}
```
Display all grades using []:
```cpp
std::cout << "\nGrades (using [] operator):" << std::endl;
    for (size_t i = 0; i < grades.size(); i++) {
        std::cout << "  Grade " << i + 1 << ": " << grades[i] << std::endl;
    }
```
Display all grades using at():
```cpp
  std::cout << "\nAccessing specific grades using at() method:" << std::endl;
    std::cout << "  First grade: " << grades.at(0) << std::endl;
    std::cout << "  Last grade: " << grades.at(grades.size() - 1) << std::endl;
```
Calculate average and find highest grade:
```cpp
double sum = 0.0;
  for (double grade : grades) {
    sum += grade;
  }
  double average = sum / grades.size();

  std::cout << "\nAverage grade: " << average << std::endl;

  double highest = *std::max_element(grades.begin(), grades.end());
  std::cout << "Highest grade: " << highest << std::endl;
```
Trying safe access:
```cpp
 try {
        std::cout << "\nTrying to access valid index with at(): ";
        std::cout << grades.at(2) << std::endl;

        std::cout << "Trying to access invalid index with at(): ";
        std::cout << grades.at(100) << std::endl;  // This will throw an exception
    } catch (const std::out_of_range& e) {
        std::cout << "Exception caught: " << e.what() << std::endl;
    }

```
Output:
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week1
2/problem_set01$ ./problem1-1
=== Grade Management System ===

Total number of grades: 5

Grades (using [] operator):
  Grade 1: 85.5
  Grade 2: 92
  Grade 3: 78.5
  Grade 4: 95.5
  Grade 5: 88

Accessing specific grades using at() method:
  First grade: 85.5
  Last grade: 88

Average grade: 87.9
Highest grade: 95.5

=== Difference between [] and at() ===
[] operator does not perform bounds checking
at() method performs bounds checking and throws exception if out of range

Trying to access valid index with at(): 78.5
Trying to access invalid index with at(): Exception caught: vector::_M_range_check: __n (which is 100) >= this->size() (which is 5)
```

2. Problem 1-2
Starter Code:
```cpp
#include <vector>
#include <string>
#include <algorithm>
#include <iostream>

class StudentRoster {
private:
    std::vector<std::string> students;
public:
    void addStudent(const std::string& name);
    void insertStudent(const std::string& name, size_t position);
    void removeStudent(const std::string& name);
    void displayStudents() const;
};

```
Implemented:
addStudent:
```cpp
    void addStudent(const std::string& name) {
        students.push_back(name);
    }
```
insertStudent
```cpp
void insertStudent(const std::string& name, size_t position) {
        if (position > students.size()) {
            std::cout << "Invalid position. Appending to end instead.\n";
            students.push_back(name);
            return;
        }
        students.insert(students.begin() + position, name);
    }
```
removeStudent
```cpp
 void removeStudent(const std::string& name) {
        auto it = std::find(students.begin(), students.end(), name);
        if (it != students.end()) {
            students.erase(it);
        } else {
            std::cout << "Student \"" << name << "\" not found.\n";
        }
    }
```
displayStudent:
```cpp
void displayStudents() const {
        if (students.empty()) {
            std::cout << "Roster is empty.\n";
            return;
        }
        std::cout << "Student Roster:\n";
        for (size_t i = 0; i < students.size(); ++i) {
            std::cout << "  [" << i << "] " << students[i] << "\n";
        }
    }
```
Output:
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/wee
k12/problem_set01$ ./problem1-2
Student Roster:
  [0] Alice
  [1] Bob
  [2] Charlie

--- Inserting Diana at position 1 ---
Student Roster:
  [0] Alice
  [1] Diana
  [2] Bob
  [3] Charlie

--- Removing Bob ---
Student Roster:
  [0] Alice
  [1] Diana
  [2] Charlie

--- Attempting to remove non-existent student ---
Student "Zach" not found.

--- Inserting at invalid position 100 ---
Invalid position. Appending to end instead.
Student Roster:
  [0] Alice
  [1] Diana
  [2] Charlie
  [3] Eve
```

3. Problem 1-3:
Starter Code:
```cpp
#include <chrono>

auto start = std::chrono::high_resolution_clock::now();
// ... operation to time
auto end = std::chrono::high_resolution_clock::now();
auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
```
Implemented:
high_resolution_clock (vecFront)
```cpp
auto start = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < OPS; ++i) vec.insert(vec.begin(), i);
  auto end = std::chrono::high_resolution_clock::now();
  auto vecFront =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count();
```
listFront
```cpp
 start = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < OPS; ++i) lst.push_front(i);
  end = std::chrono::high_resolution_clock::now();
  auto listFront =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count();
```
vecBack
```cpp
  start = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < OPS; ++i) vec.push_back(i);
  end = std::chrono::high_resolution_clock::now();
  auto vecBack =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count();
```
listback
```cpp
  start = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < OPS; ++i) lst.push_back(i);
  end = std::chrono::high_resolution_clock::now();
  auto listBack =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count();
```
vecAccess
```cpp
  start = std::chrono::high_resolution_clock::now();
  volatile int sink = 0;
  for (int i = 0; i < OPS; ++i) sink = vec[vec.size() / 2];
  end = std::chrono::high_resolution_clock::now();
  auto vecAccess =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count();
```
Output
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week1
2/problem_set01$ ./problem1-3
Front insertion:
  Vector: 1704 µs
  List:   480 µs (winner)

Back insertion:
  Vector: 28 µs (winner)
  List:   70 µs

Middle access:
  Vector: 11 µs
  List:   N/A (no random access)
```