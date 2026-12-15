#include "Book.h"
#include <ctime>

class Session {
private:
  Book book;
  int CurrentPage;
  // pair<string, string> dateTime;
  time_t dateTime;

public:
  Session() = delete;
  Session(Book, int, time_t);
  Session start();
  int getCurrentPage();
  int getCurrentBookPage();
  void nextPage();
  void previousPage();
  void print();
};