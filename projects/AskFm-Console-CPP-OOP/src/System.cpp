#include "System.h"
#include <iostream>

using namespace std;

void System::start() {
  User user;
  loginMenu(user);
}

void System::printLoginMenu() {
  string indent(10, ' ');
  cout << "Menu:\n";
  vector<string> logins = {"1: Login", "2: Sign Up"};
  for (auto line : logins) {
    cout << indent << line << '\n';
  }
  cout << "Enter number in range [1-2]: ";
}

void System::loginMenu(User &user) {
  bool success = false;
  while (!success) {
    printLoginMenu();
    int option;
    cin >> option;
    if (option)
      if (option == 1)
        success = uManager.login(user);
      else
        success = uManager.signup(user);
  }
  optionsMenu(user);
}

void System::printOptionsMenu() {

  vector<string> menu = {"1: Print Questions to Me",
                         "2: Print Questions From Me",
                         "3: Answer Question",
                         "4: Delete Question",
                         "5: Ask Question",
                         "6: List System Users",
                         "7: Feed",
                         "8: Logout"};
  for (string s : menu)
    cout << s << '\n';
  cout << "Enter number in range [1-8]: ";
}

void System::optionsMenu(User &user) {
  bool success = false;
  while (!success) {
    printOptionsMenu();
    int choice;
    cin >> choice;
    if (!(choice >= 1 and choice <= 8))
      continue;
    if (choice == 1)
      qManager.printAllQuestionToMe(user);
    else if (choice == 2)
      qManager.printAllQuestionFromMe(user);
    else if (choice == 3)
      qManager.answerQuestion(user);
    else if (choice == 4)
      qManager.deleteQuestion(user);
    else if (choice == 5)
      qManager.askQuestion(user);
    else if (choice == 6)
      uManager.listAllUsers();
    else if (choice == 7)
      qManager.feed();
    else
      break;
  }
}