#include "UserManager.h"
#include <iostream>
#include <userType.h>
using namespace std;

UserManager::UserManager() {
  this->users.push_back(User("ahmed", "111", "ahmedessam", "ahmed@mail.com", userType::ADMIN));
  this->numberOfUsers = 1;
}

void UserManager::printAll() {
  for (int i = 0; i < this->users.size(); i++) {
    this->users[i].viewProfile();
  }
}
int UserManager::userExist(string &username, string &password) {
  for (int i = 0; i < this->users.size(); i++) {
    if (users[i].getUsername() == username &&
        users[i].getPassword() == password) {
      return i;
    }
  }
  return -1;
}
User UserManager::login() {
  while (true) {
    cout << "Enter your username & password: ";
    string username, password;
    cin >> username;
    cin >> password;
    int userIdx = userExist(username, password);
    if (userIdx != -1)
      return this->users[userIdx];
    cout << "Wrong username or password Try again\n";
  }
}

User UserManager::signUp() {
  cout << "Enter username (no spaces): ";
  string username, password;
  cin >> username;
  cout << "Enter password (no spaces): ";
  cin >> password;
  cout << "Enter name (no spaces): ";
  string name, email;
  cin >> name;
  cout << "Enter email (no spaces): ";
  cin >> email;
  users.push_back(User(username, password, name, email));
  numberOfUsers++;
  return users[numberOfUsers - 1];
}

User UserManager::handleLogin() {
  bool loop = true;
  User currentUser;
  while (loop) {
    cout << "Enter number in range [1-2]: ";
    int choice;
    cin >> choice;
    if (!(choice >= 1 and choice <= 2))
      continue;
    loop = false;
    if (choice == 1)
      currentUser = login();
    else
      currentUser = signUp();
  }
  return currentUser;
}
int UserManager::getNumberOfUsers() { return users.size(); }

void UserManager::printLoginMenu() {
  cout << "Menu\n";
  cout << "1: Login\n";
  cout << "2: SignUp\n";
}
