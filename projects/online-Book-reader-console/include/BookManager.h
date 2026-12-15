#pragma once
#include "Book.h"
#include "Session.h"


class BookManager {
private:
  vector<Book> books;

public:
  // BookManager() = delete;
  void printAll();
  Book selectBook(int);
  int getSize();
  void addBook();
  Session handleBookSelection();
};