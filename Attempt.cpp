#include "Attempt.h"
#include <fstream>
#include <iostream>
#include <iomanip>
using namespace std;

void Attempt::submitAnswer(int qId, int ans) {
    answers.push_back({qId, ans});
}

void Attempt::calculateScore(const json& quizData) {
    quizSnapshot   = quizData;
    score          = 0;
    correctCount   = 0;
    incorrectCount = 0;
    totalQuestions = (int)quizData["questions"].size();

    for (auto& q : quizData["questions"]) {
        int qId     = q["questionId"].get<int>();
        int correct = q["correctAnswer"].get<int>();
        int marks   = q["marks"].get<int>();
        for (auto& ans : answers) {
            if (ans.first == qId) {
                if (ans.second == correct) { score += marks; correctCount++; }
                else incorrectCount++;
                break;
            }
        }
    }
}

void Attempt::saveAttempt() {
    json attempts = json::array();
    ifstream in("data/attempts.json");
    if (in.is_open() && in.peek() != ifstream::traits_type::eof())
        in >> attempts;
    in.close();

    json answersJson = json::array();
    for (auto& a : answers)
        answersJson.push_back({{"questionId",a.first},{"chosen",a.second}});

    attempts.push_back({
        {"userId",    userId},   {"username",   username},
        {"quizId",    quizId},   {"score",      score},
        {"correct",   correctCount}, {"incorrect", incorrectCount},
        {"timeTaken", timeTakenSeconds}, {"answers", answersJson}
    });

    ofstream out("data/attempts.json");
    out << attempts.dump(4);
}

string Attempt::getBadge() const {
    if (score == totalQuestions)  return "Perfect Score";
    if (timeTakenSeconds < 60)    return "Lightning Fast";
    if (timeTakenSeconds < 180)   return "Speed Star";
    if (timeTakenSeconds < 300)   return "Quick Thinker";
    return "Quiz Enthusiast";
}

void Attempt::generateFeedback() {
    long long mins = timeTakenSeconds / 60;
    long long secs = timeTakenSeconds % 60;
    cout << "\n========== Quiz Result ==========\n";
    cout << "Score        : " << score << "/" << totalQuestions << "\n";
    cout << "Correct      : " << correctCount << "\n";
    cout << "Incorrect    : " << incorrectCount << "\n";
    cout << "Time Taken   : " << mins << " min " << secs << " sec\n";
    cout << "Badge Earned : " << getBadge() << "\n";
    cout << "=================================\n";

    cout << "\nWould you like to review your answers? (1=Yes / 0=No): ";
    int ch; cin >> ch;
    if (ch == 1) showReview();
}

void Attempt::showReview() {
    cout << "\n========================================\n";
    cout << "           QUIZ REVIEW\n";
    cout << "========================================\n";
    int qNum = 1;
    for (auto& q : quizSnapshot["questions"]) {
        int qId     = q["questionId"].get<int>();
        int correct = q["correctAnswer"].get<int>();
        int chosen  = -1;
        for (auto& ans : answers)
            if (ans.first == qId) { chosen = ans.second; break; }

        cout << "\nQ" << qNum++ << ". " << q["questionText"].get<string>() << "\n";
        cout << string(45,'-') << "\n";
        auto& opts = q["options"];
        for (int i = 0; i < (int)opts.size(); i++) {
            int optNum = i + 1;
            string prefix = "     ";
            if      (optNum == correct && optNum == chosen) prefix = " [OK] ";
            else if (optNum == correct)                     prefix = " [OK] ";
            else if (optNum == chosen)                      prefix = " [XX] ";
            cout << prefix << optNum << ") " << opts[i].get<string>();
            if      (optNum == correct && optNum == chosen) cout << "  <-- Your answer (Correct!)";
            else if (optNum == correct)                     cout << "  <-- Correct Answer";
            else if (optNum == chosen)                      cout << "  <-- Your answer (Wrong)";
            cout << "\n";
        }
        cout << ((chosen == correct) ? "  Result: CORRECT" : "  Result: WRONG") << "\n";
    }
    cout << "\n========================================\n";
    cout << "  End of Review  |  Score: " << score << "/" << totalQuestions << "\n";
    cout << "========================================\n";
}
