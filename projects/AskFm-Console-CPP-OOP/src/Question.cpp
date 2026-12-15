#include "Question.h"
#include <iostream>
using namespace std;

Question::Question()
    : parentId(-1), id(-1), from(-1), to(-1), ans(" "), body(" "),
      anonymousQuestion(false) {}

Question::Question(int parentId, int id, int from, int to, string body,
                   string ans, bool anonymousQuestion)
    : parentId(parentId), id(id), from(from), to(to), body(body), ans(ans),
      anonymousQuestion(anonymousQuestion) {}

Question &Question::operator=(const Question &anotherQuestion) {
  this->parentId = anotherQuestion.parentId;
  this->id = anotherQuestion.id;
  this->from = anotherQuestion.from;
  this->to = anotherQuestion.to;
  this->body = anotherQuestion.body;
  this->from = anotherQuestion.from;
  this->anonymousQuestion = anotherQuestion.anonymousQuestion;
  return *this;
}

Question::Question(const vector<string> &tokens) {
  this->parentId = stoi(tokens[0]);
  this->id = stoi(tokens[1]);
  this->from = stoi(tokens[2]);
  this->to = stoi(tokens[3]);
  this->body = tokens[4];
  this->ans = tokens[5];
  this->anonymousQuestion = stoi(tokens[6]);
}

string Question::getAns() const { return this->ans; }
bool Question::getAnonymous() const { return this->anonymousQuestion; }
string Question::getBody() { return this->body; }

void Question::print(bool thread) {
  if (this->parentId != -1 && thread) {
    printThreadQuestion();
    return;
  }
  printBody();
  printAns();
}

int Question::getId() const { return this->id; }
int Question::getFromId() const { return this->from; }
int Question::getToId() const { return this->to; }
int Question::getParentId() const { return this->parentId; }

void Question::printThreadQuestion() {
  cout << string(10, ' ') << "Thread: ";
  this->printBody();
  cout << string(10, ' ') << "Thread: ";
  this->printAns();
}

void Question::setAns(string ans) { this->ans = ans; }

void Question::printBody() const {
  string fromString = "user id(" + to_string(this->from) + ")";
  if (this->from == -1)
    fromString = "ANONNYMOUS";
  printf("Question ID(%d) from %s  Question: %s.\n", this->id,
         fromString.c_str(), this->body.c_str());
}

void Question::printAns() {
  string answer = this->ans.c_str();
  if (ans == " ")
    ans = "NOT ANSWERED YET";
  printf("%s Answer: %s\n\n", string(10, ' ').c_str(), this->ans.c_str());
}