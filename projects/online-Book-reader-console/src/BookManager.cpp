#include "BookManager.h"

void BookManager::printAll() {
  for (auto book : books) {
    book.print();
  }
}

Book BookManager::selectBook(int idx) { return this->books[idx]; }