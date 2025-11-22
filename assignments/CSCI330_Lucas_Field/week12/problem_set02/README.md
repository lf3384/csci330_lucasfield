1. Problem 2-1
Starter Code:
N/A
Implemented:
Includes
```cpp
#include <iostream>
#include <map>
#include <string>
```
Grab input of words
```cpp
int main() {
  std::map<std::string, int> wordCounts;
  std::string word;

  std::cout << "Enter words (type 'quit' to finish):\n";
  while (std::cin >> word && word != "quit") {
    wordCounts[word]++;
  }
  ...
}
```
Find most frequent:
```cpp
std::string mostFrequent;
  int maxCount = 0;
  for (const auto& [w, count] : wordCounts) {
    if (count > maxCount) {
      maxCount = count;
      mostFrequent = w;
    }
  }
```
Print most frequent
```cpp
if (!mostFrequent.empty()) {
    std::cout << "\nMost frequent word: " << mostFrequent << " (" << maxCount
              << " times)\n";
  }
```
Output:
```output
2/problem_set02$ g++ -o problem2-1 problem2-1.cpp
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week1
2/problem_set02$ ./problem2-1
Enter words (type 'quit' to finish):
apple apple apple apple orange banana muffin
quit

Word frequencies:
apple: 4
banana: 1
muffin: 1
orange: 1

Most frequent word: apple (4 times)
```
2. Problem 2-2
Starter Code
```cpp
#include <set>
#include <algorithm>
#include <iterator>

std::set<int> setUnion(const std::set<int>& set1, const std::set<int>& set2);
std::set<int> setIntersection(const std::set<int>& set1, const std::set<int>& set2);
std::set<int> setDifference(const std::set<int>& set1, const std::set<int>& set2);
```
Implemented:
setUnion
```cpp
std::set<int> setUnion(const std::set<int>& set1, const std::set<int>& set2) {
  std::set<int> result;
  std::set_union(set1.begin(), set1.end(), set2.begin(), set2.end(),
                 std::inserter(result, result.begin()));
  return result;
}
```
setDifference
```cpp
std::set<int> setDifference(const std::set<int>& set1,
                            const std::set<int>& set2) {
  std::set<int> result;
  std::set_difference(set1.begin(), set1.end(), set2.begin(), set2.end(),
                      std::inserter(result, result.begin()));
  return result;
}
```
printSet
```cpp
void printSet(const std::string& label, const std::set<int>& s) {
  std::cout << label << ": { ";
  for (int elem : s) std::cout << elem << " ";
  std::cout << "}\n";
}
```
Test with main:
```cpp
int main() {
  std::set<int> A = {1, 2, 3, 4, 5};
  std::set<int> B = {4, 5, 6, 7, 8};

  printSet("Set A", A);
  printSet("Set B", B);
  std::cout << "\n";

  printSet("Union (A ∪ B)", setUnion(A, B));
  printSet("Intersection (A ∩ B)", setIntersection(A, B));
  printSet("Difference (A - B)", setDifference(A, B));
  printSet("Difference (B - A)", setDifference(B, A));

  return 0;
}
```
Output
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week1
2/problem_set02$ ./problem2-2
Set A: { 1 2 3 4 5 }
Set B: { 4 5 6 7 8 }

Union (A ∪ B): { 1 2 3 4 5 6 7 8 }
Intersection (A ∩ B): { 4 5 }
Difference (A - B): { 1 2 3 }
Difference (B - A): { 6 7 8 }
```
3. Problem 2-3
Starter Code:
N/A
Implemented:
Includes
```cpp
#include <map>
#include <set>
#include <string>
#include <iostream>
```
addStudent
```cpp
std::map<int, std::string> idToName;
std::map<std::string, double> nameToGPA;
std::set<std::string> honorRoll;

void addStudent(int id, const std::string& name, double gpa) {
    idToName[id] = name;
    nameToGPA[name] = gpa;
    if (gpa >= 3.5) {
        honorRoll.insert(name);
    }
}
```
findGPAById
```cpp
double findGPAById(int id) {
    auto it = idToName.find(id);
    if (it == idToName.end()) {
        std::cout << "Student ID not found\n";
        return -1.0;
    }
    return nameToGPA[it->second];
}
```
listHonorRoll
```cpp
void listHonorRoll() {
    std::cout << "Honor Roll Students:\n";
    for (const auto& name : honorRoll) {
        std::cout << "  " << name << " (GPA: " << nameToGPA[name] << ")\n";
    }
}
```
displayAllStudents
```cpp
void displayAllStudents() {
    std::cout << "All Students:\n";
    for (const auto& [id, name] : idToName) {
        std::cout << "  ID: " << id << ", Name: " << name
                  << ", GPA: " << nameToGPA[name] << "\n";
    }
}
```
Test using main
```cpp
int main() {
    addStudent(101, "Alice", 3.8);
    addStudent(102, "Bob", 3.2);
    addStudent(103, "Charlie", 3.9);
    addStudent(104, "Diana", 3.4);

    displayAllStudents();
    std::cout << "\n";

    listHonorRoll();
    std::cout << "\n";

    std::cout << "GPA for ID 102: " << findGPAById(102) << "\n";
    std::cout << "GPA for ID 103: " << findGPAById(103) << "\n";

    return 0;
}
```
Output
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week1
2/problem_set02$ ./problem2-3
All Students:
  ID: 101, Name: Alice, GPA: 3.8
  ID: 102, Name: Bob, GPA: 3.2
  ID: 103, Name: Charlie, GPA: 3.9
  ID: 104, Name: Diana, GPA: 3.4

Honor Roll Students:
  Alice (GPA: 3.8)
  Charlie (GPA: 3.9)

GPA for ID 102: 3.2
GPA for ID 103: 3.9
```
