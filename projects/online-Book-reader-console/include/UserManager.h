#pragma once
#include "User.h"
#include <vector>

class UserManager{
    private:
        vector<User> users;
        size_t numberOfUsers;
    public:
        UserManager();
        void printAll();
        int userExist(string&, string&);
        User login();
        User signUp();
        int getNumberOfUsers();
        ~UserManager() = delete;
};