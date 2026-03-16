#pragma once

#include <string>
using namespace std;

class IAccount {
protected:
    int    userId;
    string name;
    string email;
    string password;
    string role;

public:
    IAccount() : userId(0) {}
    virtual ~IAccount() {}

    virtual bool login(const string& username, const string& pass) = 0;
    virtual void logout() = 0;


    int    getUserId()  const { return userId; }
    string getName()    const { return name; }
    string getEmail()   const { return email; }
    string getRole()    const { return role; }


    void setName(const string& n)     { name = n; }
    void setEmail(const string& e)    { email = e; }
    void setPassword(const string& p) { password = p; }
};
