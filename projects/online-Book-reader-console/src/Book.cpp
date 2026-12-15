#include "Book.h"

Book::Book(string isbn, string title, string authorName, int numberOfPages,
           vector<string> pages) {
  this->ISBN = isbn;
  this->title = title;
  this->AuthorName = authorName;
  this->numberOfPages = numberOfPages;
  this->pages = pages;
}

int Book::getNumberOfPages() { return this->numberOfPages; }

Book::Book() {}
void Book::print() { printf("%s\n", this->title.c_str()); }
string Book::getBookTitle() { return this->title; }