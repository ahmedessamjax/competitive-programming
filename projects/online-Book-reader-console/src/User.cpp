#include "User.h"
#include <iostream>

using namespace std;

User::User() {}

User::User(string username, string password, string name, string email,
           userType usertype) {
  this->username = username;
  this->password = password;
  this->name = name;
  this->email = email;
  this->usertype = usertype;
}

void User::viewProfile() {
  cout << "Current Profile\n";
  printf("Name: %s\nEmail: %s\nusername: %s\nType: %s\n", this->name.c_str(),
         this->email.c_str(), this->username.c_str(), this->getType().c_str());
}

string User::getType() {
  string type = "Customer";
  if (this->usertype == userType::ADMIN)
    type = "Admin";
  return type;
}

string User::getName() { return this->name; }
string User::getUsername() { return this->username; }
string User::getPassword() { return this->password; }