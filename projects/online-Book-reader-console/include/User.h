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
  string getUsername();
  string getPassword();
  void viewProfile();

public:
  User();
  User(string, string, string, string, type = type::CUSTOMER);
  string getType();

  virtual ~User() = default;
};