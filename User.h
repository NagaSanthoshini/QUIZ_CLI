#pragma once

#include "IAccount.h"

class User : public IAccount {
public:
    User() {}

   
    bool login(const string& username, const string& pass) override;
    void logout() override;

    void registerUser();
    void viewAvailableQuizzes() const;
    void viewUpcomingQuizzes()  const;
    void viewPastAttempts()     const;
};
