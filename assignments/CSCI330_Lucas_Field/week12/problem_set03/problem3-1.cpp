#include <chrono>
#include <iostream>
#include <map>
#include <random>
#include <unordered_map>

int main() {
  const int NUM_ELEMENTS = 100000;
  const int NUM_LOOKUPS = 10000;

  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<> dist(1, 1000000);

  std::vector<int> data(NUM_ELEMENTS);
  for (int i = 0; i < NUM_ELEMENTS; ++i) {
    data[i] = dist(gen);
  }

  std::map<int, int> ordered;
  std::unordered_map<int, int> unordered;

  auto start = std::chrono::high_resolution_clock::now();
  for (int val : data) {
    ordered[val] = val;
  }
  auto end = std::chrono::high_resolution_clock::now();
  auto orderedInsert =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count();

  start = std::chrono::high_resolution_clock::now();
  for (int val : data) {
    unordered[val] = val;
  }
  end = std::chrono::high_resolution_clock::now();
  auto unorderedInsert =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count();

  start = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < NUM_LOOKUPS; ++i) {
    volatile auto it = ordered.find(data[i]);
  }
  end = std::chrono::high_resolution_clock::now();
  auto orderedLookup =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count();

  start = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < NUM_LOOKUPS; ++i) {
    volatile auto it = unordered.find(data[i]);
  }
  end = std::chrono::high_resolution_clock::now();
  auto unorderedLookup =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start)
          .count();

  std::cout << "Insertion (" << NUM_ELEMENTS << " elements):\n";
  std::cout << "  std::map:           " << orderedInsert << " µs\n";
  std::cout << "  std::unordered_map: " << unorderedInsert << " µs\n\n";

  std::cout << "Lookup (" << NUM_LOOKUPS << " searches):\n";
  std::cout << "  std::map:           " << orderedLookup << " µs\n";
  std::cout << "  std::unordered_map: " << unorderedLookup << " µs\n";

  return 0;
}
