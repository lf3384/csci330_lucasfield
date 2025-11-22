#include <algorithm>
#include <iostream>
#include <vector>

int main() {
  std::vector<double> grades;

  grades.push_back(85.5);
  grades.push_back(92.0);
  grades.push_back(78.5);
  grades.push_back(95.5);
  grades.push_back(88.0);

  std::cout << "=== Grade Management System ===" << std::endl;
  std::cout << "\nTotal number of grades: " << grades.size() << std::endl;

  std::cout << "\nGrades (using [] operator):" << std::endl;
  for (size_t i = 0; i < grades.size(); i++) {
    std::cout << "  Grade " << i + 1 << ": " << grades[i] << std::endl;
  }

  std::cout << "\nAccessing specific grades using at() method:" << std::endl;
  std::cout << "  First grade: " << grades.at(0) << std::endl;
  std::cout << "  Last grade: " << grades.at(grades.size() - 1) << std::endl;

  double sum = 0.0;
  for (double grade : grades) {
    sum += grade;
  }
  double average = sum / grades.size();

  std::cout << "\nAverage grade: " << average << std::endl;

  double highest = *std::max_element(grades.begin(), grades.end());
  std::cout << "Highest grade: " << highest << std::endl;

  std::cout << "\n=== Difference between [] and at() ===" << std::endl;
  std::cout << "[] operator does not perform bounds checking" << std::endl;
  std::cout << "at() method performs bounds checking and throws exception if "
               "out of range"
            << std::endl;

  try {
    std::cout << "\nTrying to access valid index with at(): ";
    std::cout << grades.at(2) << std::endl;

    std::cout << "Trying to access invalid index with at(): ";
    std::cout << grades.at(100) << std::endl;
  } catch (const std::out_of_range& e) {
    std::cout << "Exception caught: " << e.what() << std::endl;
  }

  return 0;
}
