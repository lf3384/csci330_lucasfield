#include <algorithm>
#include <iostream>
#include <vector>

int main() {
  std::vector<int> numbers{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

  // BUGGY CODE - Don't run this as-is!
  // for(auto it = numbers.begin(); it != numbers.end(); ++it) {
  //     if(*it % 2 == 0) {
  //         numbers.erase(it);  // This invalidates the iterator!
  //     }
  // }

  // TODO: Fix the above code to safely remove even numbers
  // Hint: erase() returns an iterator to the next element
  {
    std::vector<int> numbers{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    for (auto it = numbers.begin(); it != numbers.end();) {
      if (*it % 2 == 0) {
        it = numbers.erase(it);  // erase returns next iterator
      } else {
        ++it;
      }
    }

    std::cout << "Odd numbers remaining: ";
    for (const auto& num : numbers) {
      std::cout << num << " ";
    }
    std::cout << "\n";

    return 0;
  }
}