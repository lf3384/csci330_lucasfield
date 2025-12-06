#include <iostream>
#include <vector>

int main() {
  std::vector<int> numbers{10, 20, 30, 40, 50};

  std::vector<int>::iterator it = numbers.begin();
  std::cout << "First: " << *it << std::endl;

  std::vector<int>::iterator last = numbers.end();
  --last;
  std::cout << "Last: " << *last << std::endl;

  std::cout << "All: ";
  for (std::vector<int>::iterator it = numbers.begin(); it != numbers.end();
       ++it) {
    std::cout << *it << " ";
  }
  std::cout << std::endl;

  return 0;
}