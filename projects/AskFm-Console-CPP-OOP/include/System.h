#pragma once
#include "Question.h"
#include "QuestionsManager.h"
#include "User.h"
#include "UsersManager.h"

using namespace std;

class System {
private:
  UsersManager uManager;
  QuesitonsManager qManager;
  void loginMenu(User &);
  void printLoginMenu() const;
  void optionsMenu(User &);
  void printOptionsMenu() const;

public:
  void start();
};