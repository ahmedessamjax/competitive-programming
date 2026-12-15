#include "Customer.h"
#include "userType.h"

Customer::Customer(string username, string password, string name,
                   string email) {
  User(username, password, name, email, userType::CUSTOMER);
}