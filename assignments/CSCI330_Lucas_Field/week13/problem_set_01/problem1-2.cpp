#include <iostream>
#include <string>
#include <vector>

int main() {
  std::vector<std::string> languages{"Python", "Java", "C++", "JavaScript"};

  // Version 1: Traditional index-based approach (like Java)
  std::cout << "Index-based:\n";
  for (size_t i = 0; i < languages.size(); ++i) {
    std::cout << languages[i] << std::endl;
  }

  // Version 2: Iterator-based approach
  std::cout << "Iterator-based:\n";
  for (auto it = languages.begin(); it != languages.end(); ++it) {
    std::cout << *it << std::endl;
  }

  // Version 3: Range-based for loop (like Python)
  std::cout << "Range-based:\n";
  for (const auto& lang : languages) {
    std::cout << lang << std::endl;
  }

  return 0;
}