#include "Session.h"

Session::Session(Book book, int currentPage, pair<string, string> dateTime) {
  this->book = book;
  this->CurrentPage = currentPage;
  this->dateTime = dateTime;
}