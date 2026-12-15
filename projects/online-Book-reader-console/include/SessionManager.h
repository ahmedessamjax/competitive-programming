#pragma once
#include "Session.h"
#include <vector>

class SessionManager {
private:
  vector<Session> sessions;

public:
  SessionManager() = delete;
  void printAll();
  Session selectSession(int);
  int getNumberOfSession();
};