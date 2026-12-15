#include "QuestionsManager.h"
#include <algorithm>
#include <set>
#include <sstream>
using namespace std;

QuesitonsManager::QuesitonsManager() {
  QuestionCount = 0;
  questionFileName = "Questions.txt";
  delimiter = ';';
  init();
}

void QuesitonsManager::init() {
  questions.clear();
  allQuesitons.clear();
  ifstream questionFileReader(questionFileName, ios::in);
  if (!questionFileReader.is_open()) {
    cout << "Can't Open Question File\n";
    return;
  }
  string line;
  while (getline(questionFileReader, line)) {
    stringstream ss(line);
    Question question(splitString(ss, delimiter));
    allQuesitons.push_back(question);
    if (question.getParentId() == -1) {
      questions[question.getId()].push_back(question);
    } else
      questions[question.getParentId()].push_back(question);
  }
  questionFileReader.close();
  this->QuestionCount = allQuesitons.size();
}

vector<string> QuesitonsManager::splitString(stringstream &ss,
                                             char delimiter) const {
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
  bool anonymousQuestion = false;
  if (!uManager.AllowAnonymousQuestions(id)) {
    cout << "NOTE: Anonymous Questions are not allowed for this user\n";
  } else {
    cout << "Would you like to ask this Question Anonymously?(y,n): ";
    char choice;
    cin >> choice;
    if (choice == 'y' || choice == 'Y')
      anonymousQuestion = true;
  }
  cout << "For Thread Question: Enter Question Id or -1 for a new Question: ";
  int thread;
  cin >> thread;
  cout << "Enter Question Text: ";
  string questionBody;
  cin.ignore(256, '\n');
  getline(cin, questionBody);
  Question question(thread, QuestionCount + 1, user.getId(), id, questionBody,
                    " ", anonymousQuestion);
  allQuesitons.push_back(question);
  refreshFile();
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
  init();
  for (int i = 0; i < allQuesitons.size(); i++) {
    if (allQuesitons[i].getFromId() == user.getId()) {
      string anonymusString = " !QA ";
      if (allQuesitons[i].getAnonymous() == 0)
        anonymusString = "";
      printf("Question Id(%d) %sto user id(%d) Question: %s\n",
             allQuesitons[i].getId(), anonymusString.c_str(),
             allQuesitons[i].getToId(), allQuesitons[i].getBody().c_str());
    }
  }
}

void QuesitonsManager::printAllQuestionToMe(User &user) {
  init();
  set<int> printed;
  for (int i = 0; i < (int)allQuesitons.size(); i++) {
    if (allQuesitons[i].getToId() == user.getId()) {
      if (printed.count(allQuesitons[i].getId()))
        continue;
      if (allQuesitons[i].getParentId() == -1 &&
          questions[allQuesitons[i].getId()].size() < 2)
        allQuesitons[i].print(), printed.insert(allQuesitons[i].getId());
      else {
        vector<Question> qs = questions[allQuesitons[i].getParentId()];
        for (int i = 0; i < qs.size(); i++) {
          if (i > 0)
            qs[i].print(true);
          else
            qs[i].print();
          printed.insert(qs[i].getId());
        }
      }
    }
  }
}

void QuesitonsManager::feed() const {
  for (auto [id, qs] : questions) {
    if (qs.size() > 1) {
      cout << "Thread Parent ";
    }
    qs[0].print();
  }
}

void QuesitonsManager::answerQuestion(User &user) {
  init();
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
      cin.ignore(256, '\n');
      getline(cin, ans);
      allQuesitons[i].setAns(ans);
    }
  }
  refreshFile();
}

void QuesitonsManager::refreshFile() {
  ofstream writer(this->questionFileName, ios::trunc);
  if (!writer.is_open()) {
    cout << "Can't Open Quesitons File\n";
    return;
  }
  for (int i = 0; i < allQuesitons.size(); i++) {
    writer << allQuesitons[i].getParentId() << delimiter
           << allQuesitons[i].getId() << delimiter
           << allQuesitons[i].getFromId() << delimiter
           << allQuesitons[i].getToId() << delimiter
           << allQuesitons[i].getBody() << delimiter << allQuesitons[i].getAns()
           << delimiter << allQuesitons[i].getAnonymous() << '\n';
  }
  writer.close();
  init();
}
