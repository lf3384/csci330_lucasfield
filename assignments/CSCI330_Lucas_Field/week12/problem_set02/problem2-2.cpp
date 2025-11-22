#include <algorithm>
#include <iostream>
#include <iterator>
#include <set>

std::set<int> setUnion(const std::set<int>& set1, const std::set<int>& set2) {
  std::set<int> result;
  std::set_union(set1.begin(), set1.end(), set2.begin(), set2.end(),
                 std::inserter(result, result.begin()));
  return result;
}

std::set<int> setIntersection(const std::set<int>& set1,
                              const std::set<int>& set2) {
  std::set<int> result;
  std::set_intersection(set1.begin(), set1.end(), set2.begin(), set2.end(),
                        std::inserter(result, result.begin()));
  return result;
}

std::set<int> setDifference(const std::set<int>& set1,
                            const std::set<int>& set2) {
  std::set<int> result;
  std::set_difference(set1.begin(), set1.end(), set2.begin(), set2.end(),
                      std::inserter(result, result.begin()));
  return result;
}

void printSet(const std::string& label, const std::set<int>& s) {
  std::cout << label << ": { ";
  for (int elem : s) std::cout << elem << " ";
  std::cout << "}\n";
}

int main() {
  std::set<int> A = {1, 2, 3, 4, 5};
  std::set<int> B = {4, 5, 6, 7, 8};

  printSet("Set A", A);
  printSet("Set B", B);
  std::cout << "\n";

  printSet("Union (A ∪ B)", setUnion(A, B));
  printSet("Intersection (A ∩ B)", setIntersection(A, B));
  printSet("Difference (A - B)", setDifference(A, B));
  printSet("Difference (B - A)", setDifference(B, A));

  return 0;
}