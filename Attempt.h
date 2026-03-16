#pragma once

#include <vector>
#include <string>
#include "../include/json.hpp"
using json = nlohmann::json;
using namespace std;

class Attempt {
private:
    int       userId;
    string    username;
    int       quizId;
    int       score;
    int       totalQuestions;
    int       correctCount;
    int       incorrectCount;
    long long timeTakenSeconds;
    vector<pair<int,int>> answers;
    json      quizSnapshot;

    string getBadge() const;

public:
    Attempt(int uid, const string& uname, int qid)
        : userId(uid), username(uname), quizId(qid),
          score(0), totalQuestions(0), correctCount(0),
          incorrectCount(0), timeTakenSeconds(0) {}

    void setTimeTaken(long long secs) { timeTakenSeconds = secs; }
    int  getScore()                   const { return score; }

    void submitAnswer(int qId, int ans);
    void calculateScore(const json& quizData);
    void saveAttempt();
    void generateFeedback();
    void showReview();
};
