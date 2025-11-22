#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

class StudentRoster {
 private:
  std::vector<std::string> students;

 public:
  void addStudent(const std::string& name) { students.push_back(name); }

  void insertStudent(const std::string& name, size_t position) {
    if (position > students.size()) {
      std::cout << "Invalid position. Appending to end instead.\n";
      students.push_back(name);
      return;
    }
    students.insert(students.begin() + position, name);
  }

  void removeStudent(const std::string& name) {
    auto it = std::find(students.begin(), students.end(), name);
    if (it != students.end()) {
      students.erase(it);
    } else {
      std::cout << "Student \"" << name << "\" not found.\n";
    }
  }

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
};

int main() {
  StudentRoster roster;

  roster.addStudent("Alice");
  roster.addStudent("Bob");
  roster.addStudent("Charlie");
  roster.displayStudents();

  std::cout << "\n--- Inserting Diana at position 1 ---\n";
  roster.insertStudent("Diana", 1);
  roster.displayStudents();

  std::cout << "\n--- Removing Bob ---\n";
  roster.removeStudent("Bob");
  roster.displayStudents();

  std::cout << "\n--- Attempting to remove non-existent student ---\n";
  roster.removeStudent("Zach");

  std::cout << "\n--- Inserting at invalid position 100 ---\n";
  roster.insertStudent("Eve", 100);
  roster.displayStudents();

  return 0;
}