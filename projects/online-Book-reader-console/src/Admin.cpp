#include "Admin.h"
#include "userType.h"

Admin::Admin()
    : User("ahmed", "111", "Ahmed Essam", "ahmed@mail.com", userType::ADMIN) {}

void Admin::addBook() {}

Admin::~Admin() = default;
