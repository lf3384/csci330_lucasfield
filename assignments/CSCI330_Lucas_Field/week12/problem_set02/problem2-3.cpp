#include <iostream>
#include <map>
#include <set>
#include <string>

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

double findGPAById(int id) {
  auto it = idToName.find(id);
  if (it == idToName.end()) {
    std::cout << "Student ID not found\n";
    return -1.0;
  }
  return nameToGPA[it->second];
}

void listHonorRoll() {
  std::cout << "Honor Roll Students:\n";
  for (const auto& name : honorRoll) {
    std::cout << "  " << name << " (GPA: " << nameToGPA[name] << ")\n";
  }
}

void displayAllStudents() {
  std::cout << "All Students:\n";
  for (const auto& [id, name] : idToName) {
    std::cout << "  ID: " << id << ", Name: " << name
              << ", GPA: " << nameToGPA[name] << "\n";
  }
}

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
