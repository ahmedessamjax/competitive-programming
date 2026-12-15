#include "Admin.h"

Admin::Admin() {
  this->username = "ahmed";
  this->password = "111";
  this->email = "ahmed@mail.com";
  this->name = "Ahmed Essam";
  User(this->username, this->password, this->name, this->email, type::ADMIN);
}
