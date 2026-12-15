#pragma once
#include "User.h"
#include <fstream>
#include <map>
using namespace std;

class UsersManager {
private:
  int userCount;
  char delimiter;
  map<int, User> users;
  string usersFileName;
  int userExist(string &, string &) const;

public:
  UsersManager();
  bool userExist(int) const;
  void init();
  void refreshFile();
  bool login(User &) ;
  bool signup(User &);
  void listAllUsers() const;
  bool AllowAnonymousQuestions(int) const;
  vector<string> splitString(stringstream &, char) const;
  ~UsersManager();
};