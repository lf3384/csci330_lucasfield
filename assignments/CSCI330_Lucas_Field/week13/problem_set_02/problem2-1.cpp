#include <iostream>
#include <string>
#include <vector>

void old_style_examples() {
  std::vector<double> grades{85.5, 92.0, 78.5, 96.0, 88.5};

  // Old style 1: Index-based
  std::cout << "Grades: ";
  for (size_t i = 0; i < grades.size(); ++i) {
    std::cout << grades[i] << " ";
  }
  std::cout << "\n";

  // Old style 2: Iterator-based
  double total = 0.0;
  for (auto it = grades.begin(); it != grades.end(); ++it) {
    total += *it;
  }
  std::cout << "Average: " << total / grades.size() << "\n";
}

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

int main() {
  std::cout << "=== Old Style ===\n";
  old_style_examples();

  std::cout << "\n=== Modern Style ===\n";
  modern_style_examples();

  return 0;
}