#include "SessionManager.h"
#include <iostream>

using namespace std;

void SessionManager::printAll() {
  int idx = 1;
  for (auto session : sessions) {
    printf("%d: ", idx++);
    session.print();
  }
}

Session SessionManager::selectSession(int idx) { return sessions[idx - 1]; }

void SessionManager::insert(Session &session) { sessions.push_back(session); }

void SessionManager::startSession(Session &session) {
  while (true) {
    printf("Current Page: %d/%d\n", session.getCurrentPage(),
           session.getCurrentBookPage());
    sessionMenu();
    int choice;
    cin >> choice;
    if (choice == 1) {
      session.nextPage();
    } else if (choice == 2) {
      session.previousPage();
    } else
      return;
  }
}

void SessionManager::sessionMenu() {
  printf("Menu\n");
  vector<string> menu{"1: Next Page", "2: Previous Page", "3: Stop Reading"};
  for (auto sentence : menu) {
    printf("%s%s\n", string(10, ' ').c_str(), sentence.c_str());
  }
}
Session &SessionManager::findSession(int idx) {
  return this->sessions[idx - 1];
}
int SessionManager::getNumberOfSession() { return sessions.size(); }

void SessionManager::handleSessionSelection() {
  this->printAll();
  printf("Which Session to open?\n");
  int endRange = this->getNumberOfSession();
  printf("Enter number in range [1-%d]\n", endRange);
  int idx;
  cin >> idx;
  Session &session = this->findSession(idx);
  this->startSession(session);
}
