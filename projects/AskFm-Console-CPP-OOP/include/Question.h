#pragma once
#include <string>
#include <vector>

using namespace std;

class Question {
private:
  int id;
  int parentId;
  // int order;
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
  int getId();
  int getFromId();
  int getToId();
  int getParentId();
  string getAns();
  void setAns(string);
  bool getAnonymous();
  void printThreadQuestion();
  string getBody();
  void printBody();
  void printAns();
};