#include <iostream>
#include <string>
#include <unordered_set>

struct Student {
  std::string name;
  int id;
  std::string major;

  bool operator==(const Student& other) const {
    return id == other.id && name == other.name && major == other.major;
  }
};

struct StudentHash {
  std::size_t operator()(const Student& s) const {
    std::size_t h1 = std::hash<std::string>{}(s.name);
    std::size_t h2 = std::hash<int>{}(s.id);
    std::size_t h3 = std::hash<std::string>{}(s.major);
    return h1 ^ (h2 << 1) ^ (h3 << 2);
  }
};

int main() {
  std::unordered_set<Student, StudentHash> students;

  students.insert({"Alice", 101, "CS"});
  students.insert({"Bob", 102, "Math"});
  students.insert({"Alice", 103, "Physics"});  // Same name, different ID
  students.insert({"Alice", 101, "CS"});       // Duplicate, won't be added

  std::cout << "Students in set (" << students.size() << "):\n";
  for (const auto& s : students) {
    std::cout << "  " << s.name << ", ID: " << s.id << ", Major: " << s.major
              << "\n";
  }

  // Test lookup
  Student search{"Alice", 101, "CS"};
  if (students.find(search) != students.end()) {
    std::cout << "\nFound Alice with ID 101\n";
  }

  return 0;
}