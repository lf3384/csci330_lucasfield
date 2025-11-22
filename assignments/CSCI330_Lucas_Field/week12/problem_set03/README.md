1. Problem 3-1
Starter Code
N/A
Implemented:
Includes:
```cpp
#include <map>
#include <unordered_map>
#include <chrono>
#include <iostream>
#include <random>
```
Generate Integers
```cpp
int main() {
    const int NUM_ELEMENTS = 100000;
    const int NUM_LOOKUPS = 10000;

    // Generate random integers
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(1, 1000000);

    std::vector<int> data(NUM_ELEMENTS);
    for (int i = 0; i < NUM_ELEMENTS; ++i) {
        data[i] = dist(gen);
    }

    std::map<int, int> ordered;
    std::unordered_map<int, int> unordered;
```
Insert ordered map
```cpp
    auto start = std::chrono::high_resolution_clock::now();
    for (int val : data) {
        ordered[val] = val;
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto orderedInsert = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
```
Insert unordered map
```cpp
    start = std::chrono::high_resolution_clock::now();
    for (int val : data) {
        unordered[val] = val;
    }
    end = std::chrono::high_resolution_clock::now();
    auto unorderedInsert = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
```
Find ordered map
```cpp
    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < NUM_LOOKUPS; ++i) {
        volatile auto it = ordered.find(data[i]);
    }
    end = std::chrono::high_resolution_clock::now();
    auto orderedLookup = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
```
Find Unordered map
```cpp
    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < NUM_LOOKUPS; ++i) {
        volatile auto it = unordered.find(data[i]);
    }
    end = std::chrono::high_resolution_clock::now();
    auto unorderedLookup = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
```
Show Results
```cpp

    std::cout << "Insertion (" << NUM_ELEMENTS << " elements):\n";
    std::cout << "  std::map:           " << orderedInsert << " µs\n";
    std::cout << "  std::unordered_map: " << unorderedInsert << " µs\n\n";

    std::cout << "Lookup (" << NUM_LOOKUPS << " searches):\n";
    std::cout << "  std::map:           " << orderedLookup << " µs\n";
    std::cout << "  std::unordered_map: " << unorderedLookup << " µs\n";

    return 0;
}
```
Output
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week1
2/problem_set03$ ./problem3-1
Insertion (100000 elements):
  std::map:           69732 µs
  std::unordered_map: 32993 µs

Lookup (10000 searches):
  std::map:           4594 µs
  std::unordered_map: 1015 µs

```

2. Problem 3-2
Starter Code:
```cpp
struct Student {
    std::string name;
    int id;
    std::string major;

    bool operator==(const Student& other) const;
};

struct StudentHash {
    std::size_t operator()(const Student& s) const;
};

// Usage: std::unordered_set<Student, StudentHash> students;
```
Implemented:
Includes
```cpp
#include <unordered_set>
#include <string>
#include <iostream>
```
struct Student bool operator
```cpp
struct Student {
    std::string name;
    int id;
    std::string major;

    bool operator==(const Student& other) const {
        return id == other.id && name == other.name && major == other.major;
    }
};
```
struct StudentHash size_t operator
```cpp
struct StudentHash {
    std::size_t operator()(const Student& s) const {
        std::size_t h1 = std::hash<std::string>{}(s.name);
        std::size_t h2 = std::hash<int>{}(s.id);
        std::size_t h3 = std::hash<std::string>{}(s.major);
        return h1 ^ (h2 << 1) ^ (h3 << 2);
    }
};
```
Test with main
```cpp
int main() {
    std::unordered_set<Student, StudentHash> students;

    students.insert({"Alice", 101, "CS"});
    students.insert({"Bob", 102, "Math"});
    students.insert({"Alice", 103, "Physics"});
    students.insert({"Alice", 101, "CS"});

    std::cout << "Students in set (" << students.size() << "):\n";
    for (const auto& s : students) {
        std::cout << "  " << s.name << ", ID: " << s.id << ", Major: " << s.major << "\n";
    }

    Student search{"Alice", 101, "CS"};
    if (students.find(search) != students.end()) {
        std::cout << "\nFound Alice with ID 101\n";
    }

    return 0;
}
```
Output
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week1
2/problem_set03$ ./problem3-2
Students in set (3):
  Alice, ID: 103, Major: Physics
  Bob, ID: 102, Major: Math
  Alice, ID: 101, Major: CS

Found Alice with ID 101
```

3. Problem 3-3
Starter Code
```cpp
struct Book {
    std::string title;
    std::string author;
    std::string category;
    bool isAvailable = true;
};
```
Includes
```cpp
#include <map>
#include <set>
#include <unordered_set>
#include <unordered_map>
#include <vector>
#include <string>
#include <iostream>
```
addBook()
```cpp
std::map<std::string, Book> books;
std::unordered_set<std::string> authors;
std::set<std::string> categories;
std::unordered_map<std::string, std::string> checkedOut;

void addBook(const std::string& isbn, const std::string& title,
             const std::string& author, const std::string& category) {
    books[isbn] = {title, author, category, true};
    authors.insert(author);
    categories.insert(category);
}
```
checkOutBook()
```cpp
void checkOutBook(const std::string& isbn, const std::string& borrower) {
    auto it = books.find(isbn);
    if (it == books.end()) {
        std::cout << "Book not found.\n";
        return;
    }
    if (!it->second.isAvailable) {
        std::cout << "Book already checked out.\n";
        return;
    }
    it->second.isAvailable = false;
    checkedOut[isbn] = borrower;
}
```
returnBook()
```cpp
void returnBook(const std::string& isbn) {
    auto it = books.find(isbn);
    if (it == books.end()) {
        std::cout << "Book not found.\n";
        return;
    }
    it->second.isAvailable = true;
    checkedOut.erase(isbn);
}
```
findBooksByAuthor()
```cpp
std::vector<Book> findBooksByAuthor(const std::string& author) {
    std::vector<Book> result;
    for (const auto& [isbn, book] : books) {
        if (book.author == author) {
            result.push_back(book);
        }
    }
    return result;
}
```
listCategories
```cpp
void listCategories() {
    std::cout << "Categories:\n";
    for (const auto& cat : categories) {
        std::cout << "  " << cat << "\n";
    }
}
```
showCheckedOutBooks
```cpp
void showCheckedOutBooks() {
    std::cout << "Checked Out Books:\n";
    if (checkedOut.empty()) {
        std::cout << "  None\n";
        return;
    }
    for (const auto& [isbn, borrower] : checkedOut) {
        std::cout << "  " << books[isbn].title << " -> " << borrower << "\n";
    }
}
```
Test with main
```cpp
int main() {
    addBook("978-0-13-110362-7", "The C Programming Language", "Kernighan", "Programming");
    addBook("978-0-201-63361-0", "Design Patterns", "Gang of Four", "Software Engineering");
    addBook("978-0-596-51774-8", "JavaScript: The Good Parts", "Crockford", "Programming");
    addBook("978-0-321-12521-7", "Domain-Driven Design", "Evans", "Software Engineering");

    listCategories();
    std::cout << "\n";

    checkOutBook("978-0-13-110362-7", "Alice");
    checkOutBook("978-0-201-63361-0", "Bob");
    showCheckedOutBooks();
    std::cout << "\n";

    returnBook("978-0-13-110362-7");
    std::cout << "After return:\n";
    showCheckedOutBooks();
    std::cout << "\n";

    std::cout << "Books in Programming category:\n";
    for (const auto& book : findBooksByAuthor("Crockford")) {
        std::cout << "  " << book.title << "\n";
    }

    return 0;
}
```
Output
```output
student@cpp-dev:~/workspace/assignments/CSCI330_Lucas_Field/week1
2/problem_set03$ ./problem3-3
Categories:
  Programming
  Software Engineering

Checked Out Books:
  Design Patterns -> Bob
  The C Programming Language -> Alice

After return:
Checked Out Books:
  Design Patterns -> Bob

Books in Programming category:
  JavaScript: The Good Parts
```