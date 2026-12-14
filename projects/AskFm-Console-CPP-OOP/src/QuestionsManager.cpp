#include "QuestionsManager.h"
#include <algorithm>
#include <set>
#include <sstream>
using namespace std;

QuesitonsManager::QuesitonsManager() {
  QuestionCount = 0;
  questionFileName = "questions.txt";
  questions.clear();
}

void QuesitonsManager::init() {
  ifstream questionFileReader(questionFileName, ios::in);
  if (!questionFileReader.is_open()) {
    cout << "Can't Open Question File\n";
    return;
  }
  string line;
  while (getline(questionFileReader, line)) {
    stringstream ss(line);
    Question question(splitString(ss, ';'));
    allQuesitons.push_back(question);
  }
  this->QuestionCount = allQuesitons.size();
  questionFileReader.close();
}

vector<string> QuesitonsManager::splitString(stringstream &ss, char delimiter) {
  string token;
  vector<string> tokens;
  while (getline(ss, token, delimiter)) {
    tokens.push_back(token);
  }
  return tokens;
}

void QuesitonsManager::askQuestion(User &user) {
  cout << "Enter userId or -1 to cancel: ";
  int id;
  cin >> id;
  if (id == -1)
    return;
  if (!uManager.userExist(id)) {
    cout << "No user with such ID\n";
    return;
  }
  if (!uManager.AllowAnonymousQuestions(id)) {
    cout << "NOTE: Anonymous Questions are not allowed for this user\n";
  }
  cout << "Would you like to ask this Question Anonymously?(y,n): ";
  char choice;
  cin >> choice;
  bool anonymousQuestion = false;
  if (choice == 'y' || choice == 'Y')
    anonymousQuestion = true;
  cout << "For Thread Question: Enter Question Id or -1 for a new Question: ";
  int thread;
  cin >> thread;
  cout << "Enter Question Text: ";
  string questionBody;
  cin >> questionBody;
  Question question(thread, QuestionCount + 1, user.getId(), id, questionBody,
                    " ", anonymousQuestion);
  allQuesitons.push_back(question);
  refreshFile();
  //   if (thread == -1) {
  //     thread = ++QuestionCount;
  //   }
  //   questions[thread].push_back(question);
}

void QuesitonsManager::deleteQuestion(User &user) {
  cout << "Enter Questino ID or -1 to cancel: ";
  int qId;
  cin >> qId;
  if (qId == -1)
    return;
  vector<Question> tmpQ;
  if (questions.count(qId)) {
    // questions.erase(qId);
    for (auto q : allQuesitons) {
      if (q.getParentId() == qId)
        continue;
      tmpQ.push_back(q);
    }
    allQuesitons = tmpQ;
  }
  for (int i = 0; i < allQuesitons.size(); i++) {
    if (allQuesitons[i].getId() != qId)
      tmpQ.push_back(allQuesitons[i]);
  }
  allQuesitons = tmpQ;
  refreshFile();
}

void QuesitonsManager::printAllQuestionFromMe(User &user) {
  set<int> printed;
  for (int i = 0; i < allQuesitons.size(); i++) {
    if (allQuesitons[i].getFromId() == user.getId()) {
      string anonymusString = " !QA ";
      if (allQuesitons[i].getAnonymous() == 0)
        anonymusString = "";
      printf("Question Id(%d)%sto user id(%d) %s Question: %s\n",
             allQuesitons[i].getId(), anonymusString, allQuesitons[i].getToId(),
             allQuesitons[i].getBody());
    }
  }
}

void QuesitonsManager::printAllQuestionToMe(User &user) {
  for (int i = 0; i < questions.size(); i++) {
    if (allQuesitons[i].getToId() == user.getId()) {
      if (allQuesitons[i].getParentId() == -1)
        allQuesitons[i].print();
      else {
        vector<Question> qs = questions[allQuesitons[i].getParentId()];
        for (int i = 0; i < qs.size(); i++) {
          if (i > 0)
            qs[i].print(true);
          else
            qs[i].print();
        }
      }
    }
  }
}

void QuesitonsManager::feed() {
  for (auto [id, qs] : questions) {
    if (qs.size() > 1) {
      cout << "Thread Parent ";
    }
    qs[0].print();
  }
}

void QuesitonsManager::answerQuestion(User &user) {
  cout << "Enter Question Id or -1 to Cancel: ";
  int qId;
  cin >> qId;
  for (int i = 0; i < allQuesitons.size(); i++) {
    if (allQuesitons[i].getId() == qId &&
        allQuesitons[i].getToId() == user.getId()) {
      if (allQuesitons[i].getAns() != " ") {
        cout << "Warning Already answer. Answer will be updated\n";
      }
      cout << "Enter Answer: ";
      string ans;
      cin >> ans;
      allQuesitons[i].setAns(ans);
    }
  }
  refreshFile();
}

void QuesitonsManager::refreshFile() {
  ofstream writer(this->questionFileName, ios::trunc);
  for (int i = 0; i < allQuesitons.size(); i++) {
    writer << allQuesitons[i].getParentId() << delimiter
           << allQuesitons[i].getFromId() << delimiter
           << allQuesitons[i].getToId() << delimiter
           << allQuesitons[i].getBody() << delimiter << allQuesitons[i].getAns()
           << delimiter << allQuesitons[i].getAnonymous() << '\n';
  }
  init();
}
