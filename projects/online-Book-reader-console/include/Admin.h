#pragma once
#include "User.h"
#include<string>
using namespace std;

class Admin : public User{
    public:
        Admin();
        void addBook();
        ~Admin();
};