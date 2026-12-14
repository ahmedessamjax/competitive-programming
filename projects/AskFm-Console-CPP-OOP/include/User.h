#pragma once
#include<string>
#include<vector>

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
    User(const vector<string>&);
    User& operator=(const User&);
    int getId();
    string getName();
    string getPassword();
    string getUsername();
    string getEmail();
    bool getAllowAnonymousQuestions();
    
    void print();
};