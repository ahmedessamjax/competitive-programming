#include "User.h"
#include <iomanip>
#include <iostream>

using namespace std;

// some random default values;
User::User() {
  name = username = password = email = "x";
  id = -1;
  allowAnonymousQuestions = false;
}

User::User(const vector<string> &tokens) {
  this->id = stoi(tokens[0]);
  this->username = tokens[1];
  this->password = tokens[2];
  this->name = tokens[3];
  this->email = tokens[4];
  this->allowAnonymousQuestions = stoi(tokens[5]);
}

User &User::operator=(const User &anotheruser) {
  this->id = anotheruser.id;
  this->name = anotheruser.name;
  this->username = anotheruser.username;
  this->password = anotheruser.password;
  this->email = anotheruser.email;
  this->allowAnonymousQuestions = anotheruser.allowAnonymousQuestions;
  return *this;
}

int User::getId() const { return this->id; }
string User::getName() const { return this->name; }
string User::getPassword() const { return this->password; }
string User::getUsername() const { return this->username; }
string User::getEmail() const { return this->email; }
bool User::getAllowAnonymousQuestions() const {
  return this->allowAnonymousQuestions;
}
void User::print() const {
  cout << "ID: " << setw(10) << left << this->id;
  cout << "Name: " << setw(10) << this->name;
  cout << '\n';
}