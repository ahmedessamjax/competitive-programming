#include "Book.h"

class Session {
private:
  Book book;
  int CurrentPage;
  pair<string, string> dateTime;

public:
  Session() = delete;
  Session(Book, int, pair<string, string>);
  void print();
};