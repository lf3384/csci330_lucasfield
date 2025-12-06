#include <iomanip>  // for setprecision
#include <iostream>
#include <string>
#include <vector>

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

int main() {
  std::vector<Student> class_roster{{"Alice", {85.0, 92.0, 78.0, 95.0}},
                                    {"Bob", {88.0, 76.0, 92.0, 85.0}},
                                    {"Charlie", {92.0, 88.0, 95.0, 90.0}}};

  // Set output precision for cleaner display
  std::cout << std::fixed << std::setprecision(2);

  // Task 1: Print each student's name and average grade
  std::cout << "Student Averages:\n";
  std::cout << "================\n";
  for (const auto& student : class_roster) {
    std::cout << student.name << ": " << student.calculate_average() << "\n";
  }
  std::cout << "\n";

  // Task 2: Find the student with the highest average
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

  // Task 3: Count how many students have an average above 85.0
  int count_above_85 = 0;
  for (const auto& student : class_roster) {
    if (student.calculate_average() > 85.0) {
      count_above_85++;
    }
  }

  std::cout << "Students with average > 85.0: " << count_above_85 << "\n";

  return 0;
}