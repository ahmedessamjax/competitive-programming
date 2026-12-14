#include "User.h"
#include <iomanip>
#include <iostream>

using namespace std;

User::User() {
  name = username = password = email = "";
  id = -1;
  allowAnonymousQuestions = false;
}

User::User(const vector<string> &tokens) {
  id = stoi(tokens[0]);
  username = tokens[1];
  password = tokens[2];
  name = tokens[3];
  email = tokens[4];
  allowAnonymousQuestions = stoi(tokens[5]);
}

User &User::operator=(const User &anotheruser) {
  this->id = anotheruser.id;
  this->username = anotheruser.username;
  this->password = anotheruser.password;
  this->email = anotheruser.email;
  this->allowAnonymousQuestions = anotheruser.allowAnonymousQuestions;
  return *this;
}

int User::getId() { return this->id; }
string User::getName() { return this->name; }
string User::getPassword() { return this->password; }
string User::getUsername() { return this->username; }
string User::getEmail() { return this->email; }
bool User::getAllowAnonymousQuestions() {
  return this->allowAnonymousQuestions;
}
void User::print() {
  cout << "ID: " << setw(10) << left << this->id;
  cout << "Name: " << setw(10) << this->name;
  cout << '\n';
}