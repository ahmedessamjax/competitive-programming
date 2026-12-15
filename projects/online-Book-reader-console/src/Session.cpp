#include "Session.h"
#include <ctime>
#include <iostream>

using namespace std;

Session::Session(Book book, int currentPage, time_t dateTime) {
  this->book = book;
  this->CurrentPage = currentPage;
  this->dateTime = dateTime;
}

int Session::getCurrentPage() { return this->CurrentPage; };
int Session::getCurrentBookPage() { return this->book.getNumberOfPages(); }
void Session::nextPage() {
  if (this->CurrentPage == this->book.getNumberOfPages())
    return;
  else
    this->CurrentPage++;
}
void Session::previousPage() {
  if (this->CurrentPage == 1)
    return;
  else
    this->CurrentPage--;
}

void Session::print() {
  char *date = ctime(&this->dateTime);
  printf("%s | page: %d/%d | %s", this->book.getBookTitle().c_str(),
         this->CurrentPage, this->book.getNumberOfPages(), date);
}
