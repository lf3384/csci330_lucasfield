#include <cctype>
#include <iostream>
#include <sstream>
#include <string>

class StringCompressor {
 public:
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

int main() {
  StringCompressor compressor;

  std::string test1 = "aaabbbccc";
  std::string test2 = "abcdef";
  std::string test3 = "aabbcc";

  std::cout << "Original: " << test1 << std::endl;
  std::string encoded1 = compressor.run_length_encode(test1);
  std::cout << "Encoded: " << encoded1 << std::endl;
  std::cout << "Decoded: " << compressor.run_length_decode(encoded1)
            << std::endl;

  std::cout << "\nDuplicate removal:" << std::endl;
  std::cout << test1 << " -> " << compressor.remove_duplicates(test1)
            << std::endl;
  std::cout << "abccba -> " << compressor.remove_duplicates("abccba")
            << std::endl;

  return 0;
}
