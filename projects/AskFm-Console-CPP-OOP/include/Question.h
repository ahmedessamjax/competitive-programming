#pragma once
#include <string>
#include <vector>

using namespace std;

class Question {
private:
  int id;
  int parentId;
  int from;
  int to;
  bool anonymousQuestion;
  string body, ans;

public:
  Question();
  Question(int, int, int, int, string, string, bool);
  Question(const vector<string> &);
  Question &operator=(const Question &anotherQuestion);
  void print(bool thread = false);
  // setters and getters
  int getId() const;
  int getFromId() const;
  int getToId() const;
  int getParentId() const;
  string getBody();
  string getAns() const;
  bool getAnonymous() const;

  void setAns(string);
  void printThreadQuestion();
  void printBody() const;
  void printAns();
};