#include "BookManager.h"
#include <iostream>
using namespace std;

void BookManager::printAll() {
  int idx = 1;
  for (auto book : books) {
    cout << idx++ << ". ";
    book.print();
  }
}

int BookManager::getSize() { return this->books.size(); }
Book BookManager::selectBook(int idx) { return this->books[idx]; }
void BookManager::addBook() {
  cout << "Enter ISBN: ";
  string isbn;
  cin >> isbn;
  cout << "Enter Title: ";
  string title;
  cin >> title;
  cout << "Enter Author Name: ";
  string author;
  cin >> author;
  cout << "Enter How many pages: ";
  int numberOfPages;
  cin >> numberOfPages;
  vector<string> pages;
  for (int i = 0; i < numberOfPages; i++) {
    cout << "Enter page #" << i + 1 << ": ";
    string page;
    cin >> page;
    pages.push_back(page);
  }
  books.push_back(Book(isbn, title, author, numberOfPages, pages));
}

Session BookManager::handleBookSelection() {
  this->printAll();
  int endRange = this->getSize();
  cout << "Enter Number in range [1-" << endRange << "]\n";
  int bookIdx;
  cin >> bookIdx;
  time_t now = time(nullptr);
  return Session(this->selectBook(bookIdx - 1), 1, now);
}