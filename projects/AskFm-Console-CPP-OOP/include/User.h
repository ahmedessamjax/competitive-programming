#pragma once
#include <string>
#include <vector>

using namespace std;
class User {
private:
  string name;
  string username;
  string password;
  string email;
  int id;
  bool allowAnonymousQuestions;

public:
  User();
  User(const vector<string> &);
  User &operator=(const User &);
  // setters and getters
  int getId() const;
  string getName() const;
  string getPassword() const;
  string getUsername() const;
  string getEmail() const;
  bool getAllowAnonymousQuestions() const;
  // methods
  void print() const;
};