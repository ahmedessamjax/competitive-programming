#pragma once
#include "Book.h"

class BookManager {
private:
  vector<Book> books;

public:
  // BookManager() = delete;
  void printAll();
  Book selectBook(int);
  int getSize();
  void addBook();
};