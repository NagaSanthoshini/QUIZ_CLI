#pragma once

#include <string>
#include "../include/json.hpp"
using json = nlohmann::json;
using namespace std;

class Leaderboard {
private:
    
    Leaderboard() {}

    json loadBoard() const;
    void saveBoard(const json& board) const;

public:
   
    static Leaderboard& getInstance() {
        static Leaderboard instance;
        return instance;
    }


    Leaderboard(const Leaderboard&)            = delete;
    Leaderboard& operator=(const Leaderboard&) = delete;

    void update(int userId, const string& username, int quizId, int score);
    void displayByQuiz(int quizId) const;
    void displayGlobal()           const;
};
