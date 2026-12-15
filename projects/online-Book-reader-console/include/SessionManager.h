#pragma once
#include "Session.h"
#include <vector>

class SessionManager {
private:
  vector<Session> sessions;
  int CurrentPage;

public:
  // SessionManager() = delete;
  void printAll();
  void insert(Session &);
  Session selectSession(int);
  void startSession(Session &);
  void sessionMenu();
  int getNumberOfSession();
  Session &findSession(int);
  void handleSessionSelection();
};