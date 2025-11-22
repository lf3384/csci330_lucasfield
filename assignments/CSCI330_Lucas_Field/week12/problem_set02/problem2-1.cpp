#include <iostream>
#include <map>
#include <string>

int main() {
  std::map<std::string, int> wordCounts;
  std::string word;

  std::cout << "Enter words (type 'quit' to finish):\n";
  while (std::cin >> word && word != "quit") {
    wordCounts[word]++;
  }

  std::cout << "\nWord frequencies:\n";
  for (const auto& [w, count] : wordCounts) {
    std::cout << w << ": " << count << "\n";
  }

  std::string mostFrequent;
  int maxCount = 0;
  for (const auto& [w, count] : wordCounts) {
    if (count > maxCount) {
      maxCount = count;
      mostFrequent = w;
    }
  }

  if (!mostFrequent.empty()) {
    std::cout << "\nMost frequent word: " << mostFrequent << " (" << maxCount
              << " times)\n";
  }

  return 0;
}