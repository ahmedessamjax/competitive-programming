#pragma once
#include "userType.h"
#include <string>
using namespace std;

class User {

protected:
  enum type { ADMIN, CUSTOMER };
  string username;
  string password;
  string name;
  string email;
  userType usertype;

public:
  User();
  User(string, string, string, string, userType = userType::CUSTOMER);
  string getPassword();
  string getUsername();
  string getType();
  string getName();
  void viewProfile();

  virtual ~User() = default;
};