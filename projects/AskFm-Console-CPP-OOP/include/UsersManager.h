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
  //   bool userExist(User&);
  //   bool userExist(string&, string&);
  int userExist(string &, string &);

public:
  UsersManager();
  bool userExist(int);
  void init();
  void refreshFile();
  bool login(User &);
  bool signup(User &);
  vector<string> splitString(stringstream &, char);
  void listAllUsers();
  bool AllowAnonymousQuestions(int);
  ~UsersManager();
};