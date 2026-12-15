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
  int userExist(string &, string &);

public:
  UsersManager();
  bool userExist(int);
  void init();
  void refreshFile();
  bool login(User &);
  bool signup(User &);
  void listAllUsers();
  bool AllowAnonymousQuestions(int);
  vector<string> splitString(stringstream &, char);
  ~UsersManager();
};