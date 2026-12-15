#include "Library.h"
#include <iostream>

using namespace std;

Library::Library() {};

void Library::start() {
  while (true) {
    uManager.printLoginMenu();
    printLoginMenu();
    CurrentUser = uManager.handleLogin();
    if (CurrentUser.getType() == "Admin") {
      handleAdminMenu();
    } else
      handleCustomerMenu();
  }
}

void Library::printLoginMenu() {
  cout << "Menu\n";
  vector<string> menu{"1: Login", "2: SignUp"};
  for (auto sentence : menu) {
    cout << string(10, ' ') << sentence << endl;
  }
}

void Library::handleAdminMenu() {
  while (true) {
    printf("\nHello %s | Admin View\n\n", this->CurrentUser.getName().c_str());
    vector<string> menu{"1: View Profile", "2: Add Book", "3: LogOut"};
    for (auto sentence : menu) {
      cout << string(10, ' ') << sentence;
      cout << endl;
    }
    cout << "Enter number in range [1-3]: ";
    int choice;
    cin >> choice;
    if (!(choice >= 1 and choice <= 3))
      continue;
    if (choice == 1)
      CurrentUser.viewProfile();
    else if (choice == 2) {
      bManager.addBook();
    } else
      break;
  }
}
void Library::handleCustomerMenu() {
  while (true) {
    printf("\nHello %s | User View\n\n", this->CurrentUser.getName().c_str());
    vector<string> menu{"1: View Profile",
                        "2: List & Select My Reading History",
                        "3: List & Select from Available Books", "4: LogOut"};
    for (auto sentence : menu) {
      cout << string(10, ' ') << sentence;
      cout << endl;
    }
    cout << "Enter number in range[1-4]: ";
    int choice;
    cin >> choice;
    if (!(choice >= 1 and choice <= 4))
      continue;
    if (choice == 1)
      CurrentUser.viewProfile();
    else if (choice == 2) {
      sManager.handleSessionSelection();
    } else if (choice == 3) {
      // Session s = handleBookSelection();
      Session s = bManager.handleBookSelection();
      sManager.startSession(s);
      sManager.insert(s);
    } else
      break;
  }
}

// Session Library::handleBookSelection() {
//   bManager.printAll();
//   int endRange = bManager.getSize();
//   cout << "Enter Number in range [1-" << endRange << "]\n";
//   int bookIdx;
//   cin >> bookIdx;
//   time_t now = time(nullptr);
//   return Session(bManager.selectBook(bookIdx - 1), 1, now);
// }

// void Library::handleSessionSelection() {
//   sManager.printAll();
//   printf("Which Session to open?\n");
//   int endRange = sManager.getNumberOfSession();
//   printf("Enter number in range [1-%d]\n", endRange);
//   int idx;
//   cin >> idx;
//   Session &session = sManager.findSession(idx);
//   sManager.startSession(session);
// }
