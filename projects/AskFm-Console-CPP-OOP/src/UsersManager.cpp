#include "UsersManager.h"
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>
using namespace std;

UsersManager::UsersManager() {
  this->userCount = 0;
  this->usersFileName = "Users.txt";
  this->users.clear();
  this->delimiter = ';';
  init();
}
void UsersManager::init() {
  ifstream usersFileReader(usersFileName, ios::in);
  if (!usersFileReader) {
    std::cout << "Can't Open Users File userfile\n";
    return;
  }
  string line;
  while (getline(usersFileReader, line)) {
    stringstream ss(line);
    User user(splitString(ss, ';'));
    users.insert({user.getId(), user});
  }
  usersFileReader.close();
  this->userCount = users.size();
}

vector<string> UsersManager::splitString(stringstream &ss,
                                         char delimiter) const {
  string token;
  vector<string> tokens;
  while (getline(ss, token, delimiter)) {
    tokens.push_back(token);
  }
  return tokens;
}

int UsersManager::userExist(string &username, string &password) const {
  for (auto it : users) {
    if (it.second.getUsername() == username &&
        it.second.getPassword() == password) {
      return it.first;
    }
  }
  return false;
}

bool UsersManager::login(User &user) {
  cout << "Enter username & password: ";
  string username, password;
  cin >> username >> password;
  int id = userExist(username, password);
  if (id != -1) {
    user = users[id];
    return true;
  }
  return false;
}

bool UsersManager::userExist(int id) const {
  for (auto it : users) {
    if (it.first == id)
      return true;
  }
  return false;
}

bool UsersManager::AllowAnonymousQuestions(int id) const {
  for (auto it : users) {
    if (it.first == id)
      return it.second.getAllowAnonymousQuestions();
  }
  return false;
}

void UsersManager::refreshFile() {
  ofstream writer(this->usersFileName, ios::trunc);
  for (auto [id, user] : users) {
    writer << user.getId() << delimiter << user.getUsername() << delimiter
           << user.getPassword() << delimiter << user.getName() << delimiter
           << user.getEmail() << delimiter << user.getAllowAnonymousQuestions()
           << '\n';
  }
  init();
}

bool UsersManager::signup(User &user) {
  cout << "Enter username (no spaces): ";
  string username;
  cin >> username;
  cout << "Enter password: ";
  string password;
  cin >> password;
  cout << "Enter Name: ";
  string name;
  cin >> name;
  cout << "Enter Email: ";
  string email;
  cin >> email;
  cout << "Allow Anonymous Questions(y,n): ";
  bool allowAnonymousQuestions = false;
  char choice;
  cin >> choice;
  if (choice == 'y' || choice == 'Y')
    allowAnonymousQuestions = true;

  if (userExist(username, password))
    return false;
  User tmpUser({to_string(++userCount), username, password, name, email,
                to_string(allowAnonymousQuestions)});

  user = tmpUser;
  users.insert({user.getId(), user});
  refreshFile();
  return true;
}

void UsersManager::listAllUsers() const {
  for (auto it : users) {
    it.second.print();
  }
}
UsersManager::~UsersManager() {
  ofstream userFileWriter(usersFileName, ios::trunc);
  if (!userFileWriter.is_open()) {
    cout << "Can't Open Users File userwriter\n";
    return;
  }
  for (auto it : users) {
    char delimiter = ';';
    User user = it.second;
    userFileWriter << to_string(user.getId()) << delimiter << user.getUsername()
                   << delimiter << user.getPassword() << delimiter
                   << user.getName() << delimiter << user.getEmail()
                   << delimiter << to_string(user.getAllowAnonymousQuestions())
                   << '\n';
  }
  userFileWriter.close();
}
