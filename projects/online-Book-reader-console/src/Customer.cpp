#include "Customer.h"

Customer::Customer(string username, string password, string name,
                   string email) {
  User(username, password, name, email, type::CUSTOMER);
}