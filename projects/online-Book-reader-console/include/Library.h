#pragma once
#include "BookManager.h"
#include "SessionManager.h"
#include "UserManager.h"

class Library {
private:
  UserManager uManager;
  BookManager bManager;
  SessionManager sManager;
  User CurrentUser;
  // void handleLogin();
  void printLoginMenu();
  void handleAdminMenu();
  void handleCustomerMenu();
  Session handleBookSelection();
  void handleSessionSelection();

public:
  Library();
  void start();
};