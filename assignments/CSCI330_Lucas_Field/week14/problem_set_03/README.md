1. Problem 3-1
Starter Code
```cpp
#include <iostream>
#include <string>
#include <sstream>

class StringCompressor {
public:
    std::string run_length_encode(const std::string& input) {
        // TODO: Implement run-length encoding
        // Example: "aaabbc" -> "a3b2c1"
        // Example: "abcd" -> "a1b1c1d1" (or return original if not shorter)

        /* your code here */
    }

    std::string run_length_decode(const std::string& encoded) {
        // TODO: Decode run-length encoded string
        // Example: "a3b2c1" -> "aaabbc"

        /* your code here */
    }

    std::string remove_duplicates(const std::string& input) {
        // TODO: Remove consecutive duplicate characters
        // Example: "aaabbbccc" -> "abc"
        // Example: "abccba" -> "abcba"

        /* your code here */
    }
};

int main() {
    StringCompressor compressor;

    std::string test1 = "aaabbbccc";
    std::string test2 = "abcdef";
    std::string test3 = "aabbcc";

    std::cout << "Original: " << test1 << std::endl;
    std::string encoded1 = compressor.run_length_encode(test1);
    std::cout << "Encoded: " << encoded1 << std::endl;
    std::cout << "Decoded: " << compressor.run_length_decode(encoded1) << std::endl;

    std::cout << "\nDuplicate removal:" << std::endl;
    std::cout << test1 << " -> " << compressor.remove_duplicates(test1) << std::endl;
    std::cout << "abccba -> " << compressor.remove_duplicates("abccba") << std::endl;

    return 0;
}
```
Implemented

run_length_encode()
```cpp
    std::string run_length_encode(const std::string& input) {
        if (input.empty()) return "";

        std::string result;
        int count = 1;

        for (size_t i = 0; i < input.length(); ++i) {
            if (i + 1 < input.length() && input[i] == input[i + 1]) {
                count++;
            } else {
                result += input[i];
                result += std::to_string(count);
                count = 1;
            }
        }

        return result.length() < input.length() ? result : input;
    }
```
run_length_decode()
```cpp
    std::string run_length_decode(const std::string& encoded) {
        std::string result;
        size_t i = 0;

        while (i < encoded.length()) {
            if (std::isalpha(encoded[i])) {
                char c = encoded[i++];

                std::string count_str;
                while (i < encoded.length() && std::isdigit(encoded[i])) {
                    count_str += encoded[i++];
                }

                int count = std::stoi(count_str);
                result.append(count, c);
            } else {
                i++;
            }
        }

        return result;
    }
```
remove_duplicates()
```cpp
    std::string remove_duplicates(const std::string& input) {
        if (input.empty()) return "";

        std::string result;
        result += input[0];

        for (size_t i = 1; i < input.length(); ++i) {
            if (input[i] != input[i - 1]) {
                result += input[i];
            }
        }

        return result;
    }
};
```
test with main
```cpp
int main() {
    StringCompressor compressor;

    std::string test1 = "aaabbbccc";
    std::string test2 = "abcdef";
    std::string test3 = "aabbcc";

    std::cout << "Original: " << test1 << std::endl;
    std::string encoded1 = compressor.run_length_encode(test1);
    std::cout << "Encoded: " << encoded1 << std::endl;
    std::cout << "Decoded: " << compressor.run_length_decode(encoded1) << std::endl;

    std::cout << "\nDuplicate removal:" << std::endl;
    std::cout << test1 << " -> " << compressor.remove_duplicates(test1) << std::endl;
    std::cout << "abccba -> " << compressor.remove_duplicates("abccba") << std::endl;

    return 0;
}
```

Output
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week14/problem
_set_03$ ./test
Original: aaabbbccc
Encoded: a3b3c3
Decoded: aaabbbccc

Duplicate removal:
aaabbbccc -> abc
abccba -> abcba
```

2. Problem 3-2
Starter Code
```cpp
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

class FuzzyMatcher {
public:
    int levenshtein_distance(const std::string& s1, const std::string& s2) {
        // TODO: Calculate edit distance between two strings
        // (insertions, deletions, substitutions needed to transform s1 to s2)

        /* your code here */
    }

    double similarity_ratio(const std::string& s1, const std::string& s2) {
        // TODO: Calculate similarity ratio (0.0 to 1.0)
        // 1.0 = identical, 0.0 = completely different
        // Formula: 1.0 - (edit_distance / max(len1, len2))

        /* your code here */
    }

    std::vector<std::string> find_similar(const std::string& query,
                                         const std::vector<std::string>& candidates,
                                         double threshold = 0.6) {
        // TODO: Find all candidates with similarity >= threshold

        /* your code here */
    }

    bool contains_pattern(const std::string& text, const std::string& pattern) {
        // TODO: Check if pattern exists allowing for * (any characters) wildcards
        // Example: pattern "he*o" matches "hello", "hero", "helllo"

        /* your code here */
    }
};

int main() {
    FuzzyMatcher matcher;

    std::cout << "Edit distance between 'kitten' and 'sitting': "
              << matcher.levenshtein_distance("kitten", "sitting") << std::endl;

    std::cout << "Similarity ratio: "
              << matcher.similarity_ratio("hello", "helo") << std::endl;

    std::vector<std::string> words = {"hello", "world", "help", "hero", "hell", "welcome"};
    auto similar = matcher.find_similar("hello", words, 0.6);

    std::cout << "Words similar to 'hello':" << std::endl;
    for (const auto& word : similar) {
        std::cout << "  " << word << " (similarity: "
                  << matcher.similarity_ratio("hello", word) << ")" << std::endl;
    }

    // Test pattern matching
    std::cout << "\nPattern matching:" << std::endl;
    std::cout << "he*o matches hello: "
              << (matcher.contains_pattern("hello", "he*o") ? "Yes" : "No") << std::endl;
    std::cout << "he*o matches world: "
              << (matcher.contains_pattern("world", "he*o") ? "Yes" : "No") << std::endl;

    return 0;
}
```

Implemented
```cpp
levenshtein_distance()
```cpp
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
                        dp[i - 1][j],      // deletion
                        dp[i][j - 1],      // insertion
                        dp[i - 1][j - 1]   // substitution
                    });
                }
            }
        }

        return dp[m][n];
    }
```
similarity_ratio()
```cpp
    double similarity_ratio(const std::string& s1, const std::string& s2) {
        if (s1.empty() && s2.empty()) return 1.0;

        int distance = levenshtein_distance(s1, s2);
        int max_len = std::max(s1.length(), s2.length());

        return 1.0 - (static_cast<double>(distance) / max_len);
    }
```
find_similar()
```cpp
    std::vector<std::string> find_similar(const std::string& query,
                                         const std::vector<std::string>& candidates,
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
```
contains_pattern()
```cpp
    bool contains_pattern(const std::string& text, const std::string& pattern) {
        return match_helper(text, pattern, 0, 0);
    }
```
private match_helper()
```cpp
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
```
test with main
```cpp
int main() {
    FuzzyMatcher matcher;

    std::cout << "Edit distance between 'kitten' and 'sitting': "
              << matcher.levenshtein_distance("kitten", "sitting") << std::endl;

    std::cout << "Similarity ratio: "
              << matcher.similarity_ratio("hello", "helo") << std::endl;

    std::vector<std::string> words = {"hello", "world", "help", "hero", "hell", "welcome"};
    auto similar = matcher.find_similar("hello", words, 0.6);

    std::cout << "Words similar to 'hello':" << std::endl;
    for (const auto& word : similar) {
        std::cout << "  " << word << " (similarity: "
                  << matcher.similarity_ratio("hello", word) << ")" << std::endl;
    }

    // Test pattern matching
    std::cout << "\nPattern matching:" << std::endl;
    std::cout << "he*o matches hello: "
              << (matcher.contains_pattern("hello", "he*o") ? "Yes" : "No") << std::endl;
    std::cout << "he*o matches world: "
              << (matcher.contains_pattern("world", "he*o") ? "Yes" : "No") << std::endl;

    return 0;
}
```

Output
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week14/problem
_set_03$ ./test
Edit distance between 'kitten' and 'sitting': 3
Similarity ratio: 0.8
Words similar to 'hello':
  hello (similarity: 1)
  help (similarity: 0.6)
  hero (similarity: 0.6)
  hell (similarity: 0.8)

Pattern matching:
he*o matches hello: Yes
he*o matches world: No
```