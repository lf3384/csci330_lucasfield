#include <iostream>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Book {
  std::string title;
  std::string author;
  std::string category;
  bool isAvailable = true;
};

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

void returnBook(const std::string& isbn) {
  auto it = books.find(isbn);
  if (it == books.end()) {
    std::cout << "Book not found.\n";
    return;
  }
  it->second.isAvailable = true;
  checkedOut.erase(isbn);
}

std::vector<Book> findBooksByAuthor(const std::string& author) {
  std::vector<Book> result;
  for (const auto& [isbn, book] : books) {
    if (book.author == author) {
      result.push_back(book);
    }
  }
  return result;
}

void listCategories() {
  std::cout << "Categories:\n";
  for (const auto& cat : categories) {
    std::cout << "  " << cat << "\n";
  }
}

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

int main() {
  addBook("978-0-13-110362-7", "The C Programming Language", "Kernighan",
          "Programming");
  addBook("978-0-201-63361-0", "Design Patterns", "Gang of Four",
          "Software Engineering");
  addBook("978-0-596-51774-8", "JavaScript: The Good Parts", "Crockford",
          "Programming");
  addBook("978-0-321-12521-7", "Domain-Driven Design", "Evans",
          "Software Engineering");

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