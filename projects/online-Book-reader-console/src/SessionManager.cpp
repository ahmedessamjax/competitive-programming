#include "SessionManager.h"

void SessionManager::printAll() {
  for (auto session : sessions) {
    session.print();
  }
}

Session SessionManager::selectSession(int idx) { return sessions[idx - 1]; }