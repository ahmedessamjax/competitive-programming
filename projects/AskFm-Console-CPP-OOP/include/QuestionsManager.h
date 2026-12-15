#pragma once
#include "Question.h"
#include "UsersManager.h"

#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

class QuesitonsManager {
private:
  int QuestionCount;
  string questionFileName;
  map<int, vector<Question>> questions;
  UsersManager uManager;
  vector<Question> allQuesitons;
  char delimiter;

public:
  QuesitonsManager();
  vector<string> splitString(stringstream &, char) const;
  void init() ;
  void askQuestion(User &user) ;
  void deleteQuestion(User &user);
  void printAllQuestionFromMe(User &);
  void printAllQuestionToMe(User &);
  void feed() const;
  void answerQuestion(User &);
  // Question checkQuestion(int) const;
  void refreshFile();
};