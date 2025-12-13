#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

class FuzzyMatcher {
 public:
  int levenshtein_distance(const std::string& s1, const std::string& s2) {
    int m = s1.length();
    int n = s2.length();

    // Create DP table
    std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1));

    // Initialize base cases
    for (int i = 0; i <= m; ++i) dp[i][0] = i;
    for (int j = 0; j <= n; ++j) dp[0][j] = j;

    // Fill DP table
    for (int i = 1; i <= m; ++i) {
      for (int j = 1; j <= n; ++j) {
        if (s1[i - 1] == s2[j - 1]) {
          dp[i][j] = dp[i - 1][j - 1];
        } else {
          dp[i][j] = 1 + std::min({
                             dp[i - 1][j],     // deletion
                             dp[i][j - 1],     // insertion
                             dp[i - 1][j - 1]  // substitution
                         });
        }
      }
    }

    return dp[m][n];
  }

  double similarity_ratio(const std::string& s1, const std::string& s2) {
    if (s1.empty() && s2.empty()) return 1.0;

    int distance = levenshtein_distance(s1, s2);
    int max_len = std::max(s1.length(), s2.length());

    return 1.0 - (static_cast<double>(distance) / max_len);
  }

  std::vector<std::string> find_similar(
      const std::string& query, const std::vector<std::string>& candidates,
      double threshold = 0.6) {
    std::vector<std::string> results;

    for (const auto& candidate : candidates) {
      double ratio = similarity_ratio(query, candidate);
      if (ratio >= threshold) {
        results.push_back(candidate);
      }
    }

    return results;
  }

  bool contains_pattern(const std::string& text, const std::string& pattern) {
    return match_helper(text, pattern, 0, 0);
  }

 private:
  bool match_helper(const std::string& text, const std::string& pattern,
                    size_t text_idx, size_t pat_idx) {
    // Both exhausted - match
    if (pat_idx == pattern.length() && text_idx == text.length()) {
      return true;
    }

    // Pattern exhausted but text remains - no match
    if (pat_idx == pattern.length()) {
      return false;
    }

    // Current pattern is wildcard
    if (pattern[pat_idx] == '*') {
      // Try matching 0 or more characters
      for (size_t i = text_idx; i <= text.length(); ++i) {
        if (match_helper(text, pattern, i, pat_idx + 1)) {
          return true;
        }
      }
      return false;
    }

    // Text exhausted but pattern has non-wildcard - no match
    if (text_idx == text.length()) {
      return false;
    }

    // Regular character - must match
    if (text[text_idx] == pattern[pat_idx]) {
      return match_helper(text, pattern, text_idx + 1, pat_idx + 1);
    }

    return false;
  }
};

int main() {
  FuzzyMatcher matcher;

  std::cout << "Edit distance between 'kitten' and 'sitting': "
            << matcher.levenshtein_distance("kitten", "sitting") << std::endl;

  std::cout << "Similarity ratio: " << matcher.similarity_ratio("hello", "helo")
            << std::endl;

  std::vector<std::string> words = {"hello", "world", "help",
                                    "hero",  "hell",  "welcome"};
  auto similar = matcher.find_similar("hello", words, 0.6);

  std::cout << "Words similar to 'hello':" << std::endl;
  for (const auto& word : similar) {
    std::cout << "  " << word
              << " (similarity: " << matcher.similarity_ratio("hello", word)
              << ")" << std::endl;
  }

  // Test pattern matching
  std::cout << "\nPattern matching:" << std::endl;
  std::cout << "he*o matches hello: "
            << (matcher.contains_pattern("hello", "he*o") ? "Yes" : "No")
            << std::endl;
  std::cout << "he*o matches world: "
            << (matcher.contains_pattern("world", "he*o") ? "Yes" : "No")
            << std::endl;

  return 0;
}