#pragma once

#include "IAccount.h"

class Admin : public IAccount {
public:
    Admin() {}

    // Polymorphism: overrides IAccount
    bool login(const string& username, const string& pass) override;
    void logout() override;

    void createQuiz();
    void addQuestion();
    void editQuiz();
    void deleteQuiz();
    void scheduleQuiz();
    void viewQuizzes()   const;
    void viewAnalytics() const;
    void createNewAdmin();
};
