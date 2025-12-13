1. Problem 1-1
Starter Code:
```cpp
#include <iostream>
#include <string>

int main() {
    // TODO: Complete these string operations

    // 1. Create a string with your name
    std::string name = /* your code here */;

    // 2. Create a greeting by concatenating "Hello, " with your name
    std::string greeting = /* your code here */;

    // 3. Add an exclamation mark at the end
    /* your code here */

    // 4. Print the length of the greeting
    std::cout << "Length: " << /* your code here */ << std::endl;

    // 5. Print the first and last characters
    std::cout << "First: " << /* your code here */ << std::endl;
    std::cout << "Last: " << /* your code here */ << std::endl;

    // 6. Convert to uppercase (you'll need to look this up!)
    /* your code here */

    return 0;
}
```

Implemented
Greetings
```cpp
int main() {
    // 1. Create a string with your name
    std::string name = "Lucas";


    // 2. Create a greeting by concatenating "Hello, " with your name
    std::string greeting = "Hello, " + name;


    // 3. Add an exclamation mark at the end
    greeting += "!";
```
Print length of greeting, first and last characters
```cpp
    // 4. Print the length of the greeting
    std::cout << "Length: " << greeting.length() << std::endl;

    // 5. Print the first and last characters
    std::cout << "First: " << greeting[0] << std::endl;
    std::cout << "Last: " << greeting[greeting.length() - 1] << std::endl;

```
Convert to uppercases
```cpp

    // 6. Convert to uppercase
    std::transform(greeting.begin(), greeting.end(), greeting.begin(),
                   [](unsigned char c) { return std::toupper(c); });
    std::cout << "Uppercase: " << greeting << std::endl;


    return 0;
}
```

Output
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week14/problem
_set_01$ ./test
Length: 13
First: H
Last: !
Uppercase: HELLO, LUCAS!
```

2. Problem 1-2
Starter Code:
```cpp
#include <iostream>
#include <string>

std::string extract_domain(const std::string& email) {
    // TODO: Extract domain from email address
    // Example: "user@example.com" -> "example.com"

    /* your code here */
}

std::string extract_filename(const std::string& path) {
    // TODO: Extract filename from file path
    // Example: "/home/user/documents/file.txt" -> "file.txt"

    /* your code here */
}

int main() {
    std::string email = "alice.smith@university.edu";
    std::string path = "/home/projects/cpp/main.cpp";

    std::cout << "Domain: " << extract_domain(email) << std::endl;
    std::cout << "Filename: " << extract_filename(path) << std::endl;

    return 0;
}
```

Implemented
extract_domain()
```cpp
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
```
extract_filenamee();
```cpp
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
```
test with main
```cpp
int main() {
    std::string email = "alice.smith@university.edu";
    std::string path = "/home/projects/cpp/main.cpp";

    std::cout << "Domain: " << extract_domain(email) << std::endl;
    std::cout << "Filename: " << extract_filename(path) << std::endl;

    return 0;
}
```

Output
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week14/problem
_set_01$ ./test
Domain: university.edu
Filename: main.cpp
```

3. Problem 1-3
Starter Code
```cpp
#include <iostream>
#include <string>
#include <cctype>

bool is_valid_password(const std::string& password) {
    // TODO: Validate password with these rules:
    // - At least 8 characters long
    // - Contains at least one uppercase letter
    // - Contains at least one lowercase letter
    // - Contains at least one digit

    /* your code here */
}

bool is_palindrome(const std::string& text) {
    // TODO: Check if text is a palindrome (reads same forwards/backwards)
    // Ignore case and spaces
    // Example: "A man a plan a canal Panama" -> true

    /* your code here */
}

int main() {
    // Test passwords
    std::cout << "Password1: " << (is_valid_password("Password1") ? "Valid" : "Invalid") << std::endl;
    std::cout << "weak: " << (is_valid_password("weak") ? "Valid" : "Invalid") << std::endl;

    // Test palindromes
    std::cout << "racecar: " << (is_palindrome("racecar") ? "Palindrome" : "Not palindrome") << std::endl;
    std::cout << "hello: " << (is_palindrome("hello") ? "Palindrome" : "Not palindrome") << std::endl;

    return 0;
}
```
Implemented
is_valid_password();
```cpp
bool is_valid_password(const std::string& password) {
    if (password.length() < 8) {
        return false;
    }
```
implement boolean flags
```cpp
    bool has_upper = false;
    bool has_lower = false;
    bool has_digit = false;
```
iterate characters in password
```cpp
    for (char c : password) {
        if (std::isupper(c)) {
            has_upper = true;
        }
        if (std::islower(c)) {
            has_lower = true;
        }
        if (std::isdigit(c)) {
            has_digit = true;
        }

        if (has_upper && has_lower && has_digit) {
            return true;
        }
    }

    return has_upper && has_lower && has_digit;
}
```

is_palindrome()
```cpp
bool is_palindrome(const std::string& text) {
    std::string cleaned;

    for (char c : text) {
        if (!std::isspace(c)) {
            cleaned += std::tolower(c);
        }
    }
```
Start from beginning and end, iterate
```cpp
    int left = 0;
    int right = cleaned.length() - 1;

    while (left < right) {
        if (cleaned[left] != cleaned[right]) {
            return false;
        }
        left++;
        right--;
    }

    return true;
}
```
test with main
```cpp
int main() {
    std::cout << "Password1: " << (is_valid_password("Password1") ? "Valid" : "Invalid") << std::endl;
    std::cout << "weak: " << (is_valid_password("weak") ? "Valid" : "Invalid") << std::endl;

    std::cout << "racecar: " << (is_palindrome("racecar") ? "Palindrome" : "Not palindrome") << std::endl;
    std::cout << "hello: " << (is_palindrome("hello") ? "Palindrome" : "Not palindrome") << std::endl;

    return 0;
}
```
Output
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week14/problem
_set_01$ ./test
Password1: Valid
weak: Invalid
racecar: Palindrome
hello: Not palindrome
```