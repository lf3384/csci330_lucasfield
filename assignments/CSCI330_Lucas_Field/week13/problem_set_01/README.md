1. Problem 1-1:
Starter Code:
```cpp
#include <vector>
#include <iostream>

int main() {
    std::vector<int> numbers{10, 20, 30, 40, 50};

    // TODO: Use iterators to complete these tasks:
    // 1. Print the first element using an iterator
    // 2. Print the last element using an iterator
    // 3. Print all elements using a traditional iterator loop

    return 0;
}
```
Implemented:
First Number iterator:
```cpp
std::vector<int>::iterator it = numbers.begin();
  std::cout << "First: " << *it << std::endl;
```
Last number iterator:
```cpp
 std::vector<int>::iterator last = numbers.end();
  --last;
  std::cout << "Last: " << *last << std::endl;
  ```
All numbers iterator:
```cpp
   std::cout << "All: ";
    for(std::vector<int>::iterator it = numbers.begin();
        it != numbers.end();
        ++it) {
        std::cout << *it << " ";
    }
```

Output:
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Luc
as_Field/week13/problem_set_01$ ./problem1-1
First: 10
Last: 50
All: 10 20 30 40 50
```
2. Problem 1-2:
Starter Code
```cpp
#include <vector>
#include <iostream>
#include <string>

int main() {
    std::vector<std::string> languages{"Python", "Java", "C++", "JavaScript"};

    // Version 1: Traditional index-based approach (like Java)
    std::cout << "Index-based:\n";
    // TODO: Print all elements using indices

    // Version 2: Iterator-based approach
    std::cout << "Iterator-based:\n";
    // TODO: Print all elements using iterators

    // Version 3: Range-based for loop (like Python)
    std::cout << "Range-based:\n";
    // TODO: Print all elements using range-based for

    return 0;
}
```
Implemented:
Index based approach
```cpp
  std::cout << "Index-based:\n";
  for (size_t i = 0; i < languages.size(); ++i) {
    std::cout << languages[i] << std::endl;
  }
```
Iterator based approach
```cpp
  // Version 2: Iterator-based approach
  std::cout << "Iterator-based:\n";
  for (auto it = languages.begin(); it != languages.end(); ++it) {
    std::cout << *it << std::endl;
  }
```
Range-based loop
```cpp
  // Version 3: Range-based for loop (like Python)
  std::cout << "Range-based:\n";
  for (const auto& lang : languages) {
    std::cout << lang << std::endl;
  }
```

Output
```output
as_Field/week13/problem_set_01$ ./probem1-2
Index-based:
Python
Java
C++
JavaScript
Iterator-based:
Python
Java
C++
JavaScript
Range-based:
Python
Java
C++
JavaScript
```
3. Problem 1-3
Starter Code
```cpp
#include <vector>
#include <iostream>

int main() {
    std::vector<int> data{1, 3, 5, 7, 9, 11, 13, 15};

    // TODO: Using iterators, accomplish these tasks:
    // 1. Print the element at position 3 (should be 7)
    // 2. Print every other element starting from the beginning
    // 3. Print the last 3 elements

    return 0;
}
```
Implemented:
Print element 1 at position 3
```cpp
  auto it = data.begin() + 3;
  std::cout << "Element at position 3: " << *it << std::endl;
```
Print every other position
```cpp
  std::cout << "Every other element: ";
  for (auto it = data.begin(); it != data.end(); it += 2) {
    std::cout << *it << " ";
  }
  std::cout << std::endl;
  ```

Print last 3
```cpp
  std::cout << "Last 3 elements: ";
  for (auto it = data.end() - 3; it != data.end(); ++it) {
    std::cout << *it << " ";
  }
  std::cout << std::endl;
```

Output
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Luc
as_Field/week13/problem_set_01$ ./test
Element at position 3: 7
Every other element: 1 5 9 13
Last 3 elements: 11 13 15
```