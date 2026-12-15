#pragma once
#include <string>
using namespace std;

class User {

protected:
  enum type { ADMIN, CUSTOMER };
  string username;
  string password;
  string name;
  string email;
  type usertype;

public:
  User();
  User(string, string, string, string, type = type::CUSTOMER);
  string getPassword();
  string getUsername();
  string getType();
  string getName();
  void viewProfile();

  virtual ~User() = default;
};