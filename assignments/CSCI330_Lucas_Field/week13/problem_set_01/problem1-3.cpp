#include <iostream>
#include <vector>

int main() {
  std::vector<int> data{1, 3, 5, 7, 9, 11, 13, 15};

  // 1. Print element at position 3
  auto it = data.begin() + 3;
  std::cout << "Element at position 3: " << *it << std::endl;

  // 2. Print every other element
  std::cout << "Every other element: ";
  for (auto it = data.begin(); it != data.end(); it += 2) {
    std::cout << *it << " ";
  }
  std::cout << std::endl;

  // 3. Print last 3 elements
  std::cout << "Last 3 elements: ";
  for (auto it = data.end() - 3; it != data.end(); ++it) {
    std::cout << *it << " ";
  }
  std::cout << std::endl;

  return 0;
}
