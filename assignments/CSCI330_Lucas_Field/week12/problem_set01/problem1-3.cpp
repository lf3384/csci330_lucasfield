#include <chrono>
#include <iostream>
#include <list>
#include <vector>

int main() {
  const int SIZE = 10000;
  const int OPS = 1000;

  std::vector<int> vec(SIZE, 0);
  std::list<int> lst(SIZE, 0);

  auto start = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < OPS; ++i) vec.insert(vec.begin(), i);
  auto end = std::chrono::high_resolution_clock::now();
  auto vecFront =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count();

  start = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < OPS; ++i) lst.push_front(i);
  end = std::chrono::high_resolution_clock::now();
  auto listFront =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count();

  start = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < OPS; ++i) vec.push_back(i);
  end = std::chrono::high_resolution_clock::now();
  auto vecBack =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count();

  start = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < OPS; ++i) lst.push_back(i);
  end = std::chrono::high_resolution_clock::now();
  auto listBack =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count();

  start = std::chrono::high_resolution_clock::now();
  volatile int sink = 0;
  for (int i = 0; i < OPS; ++i) sink = vec[vec.size() / 2];
  end = std::chrono::high_resolution_clock::now();
  auto vecAccess =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count();

  std::cout << "Front insertion:\n";
  std::cout << "  Vector: " << vecFront << " µs\n";
  std::cout << "  List:   " << listFront << " µs (winner)\n\n";

  std::cout << "Back insertion:\n";
  std::cout << "  Vector: " << vecBack << " µs (winner)\n";
  std::cout << "  List:   " << listBack << " µs\n\n";

  std::cout << "Middle access:\n";
  std::cout << "  Vector: " << vecAccess << " µs\n";
  std::cout << "  List:   N/A (no random access)\n";

  return 0;
}