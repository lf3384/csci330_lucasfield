#include <iostream>
#include <string>

std::string extract_domain(const std::string& email) {
  // TODO: Extract domain from email address
  // Example: "user@example.com" -> "example.com"

  // IMPLEMENTATION:
  size_t at_pos = email.find('@');

  if (at_pos != std::string::npos) {
    return email.substr(at_pos + 1);
  }

  return "";
}

std::string extract_filename(const std::string& path) {
  // TODO: Extract filename from file path
  // Example: "/home/user/documents/file.txt" -> "file.txt"

  // IMPLEMENTATION:
  size_t last_slash = path.find_last_of('/');

  if (last_slash != std::string::npos) {
    return path.substr(last_slash + 1);
  }

  return path;
}

int main() {
  std::string email = "alice.smith@university.edu";
  std::string path = "/home/projects/cpp/main.cpp";

  std::cout << "Domain: " << extract_domain(email) << std::endl;
  std::cout << "Filename: " << extract_filename(path) << std::endl;

  return 0;
}