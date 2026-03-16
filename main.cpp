#include <iostream>
#include <fstream>
#include <iomanip>
#include <chrono>
#include <set>
#include <cstdlib>
#include <ctime>
#include "User.h"
#include "Admin.h"
#include "Attempt.h"
#include "Leaderboard.h"
#include "QuizFactory.h"
#include "../include/json.hpp"
using namespace std;
using json = nlohmann::json;

static json loadJson(const string& path) {
    ifstream in(path);
    if (!in.is_open() || in.peek() == ifstream::traits_type::eof())
        return json::array();
    json d; in >> d; return d;
}


static time_t parseTime(const string& s) {
    struct tm t = {};
    if (sscanf(s.c_str(), "%d-%d-%d %d:%d",
        &t.tm_year,&t.tm_mon,&t.tm_mday,&t.tm_hour,&t.tm_min) != 5) return -1;
    t.tm_year -= 1900; t.tm_mon -= 1; t.tm_isdst = -1;
    return mktime(&t);
}

void printBanner(const string& title) {
    cout << "\n" << string(50,'=') << "\n";
    cout << "  " << title << "\n";
    cout << string(50,'=') << "\n";
}

void takeQuiz(User& user) {
    json quizzes = loadJson("data/quizzes.json");
    if (quizzes.empty()) { cout << "No quizzes available.\n"; return; }

    time_t now = time(nullptr);

    vector<json*> available;
    for (auto& q : quizzes) {
        string st = q.value("scheduledTime","");
        if (!st.empty()) {
            time_t scheduled = parseTime(st);
            if (scheduled != -1 && scheduled > now)
                continue; 
        }
        available.push_back(&q);
    }

    if (available.empty()) {
        cout << "No quizzes available to take right now.\n";
        cout << "Check 'View Upcoming Quizzes' for scheduled ones.\n";
        return;
    }

 
    set<string> catSet;
    for (auto* q : available) catSet.insert((*q)["category"].get<string>());
    vector<string> categories(catSet.begin(), catSet.end());

    cout << "\n===== Select Category =====\n";
    for (int i=0;i<(int)categories.size();i++)
        cout << "  " << i+1 << ". " << categories[i] << "\n";
    cout << "Choice: ";
    int catChoice; cin >> catChoice;
    if (catChoice<1||catChoice>(int)categories.size()) { cout<<"Invalid.\n"; return; }
    string selCat = categories[catChoice-1];


    vector<json*> filtered;
    for (auto* q : available)
        if ((*q)["category"].get<string>() == selCat) filtered.push_back(q);

    cout << "\n===== Select Quiz =====\n";
    cout << left << setw(5)<<"No." << setw(30)<<"Topic" << "Questions\n";
    cout << string(45,'-') << "\n";
    for (int i=0;i<(int)filtered.size();i++)
        cout << "  " << left << setw(4) << i+1
             << setw(30) << (*filtered[i])["subCategory"].get<string>()
             << (*filtered[i])["questions"].size() << " Qs\n";
    cout << "Choice: ";
    int topicChoice; cin >> topicChoice;
    if (topicChoice<1||topicChoice>(int)filtered.size()) { cout<<"Invalid.\n"; return; }

    json& quiz = *filtered[topicChoice-1];
    if (quiz["questions"].empty()) { cout<<"No questions in this quiz.\n"; return; }

    cout << "\n---------------------------------\n";
    cout << "Quiz    : " << quiz["title"].get<string>() << "\n";
    cout << "Duration: " << quiz.value("duration",10) << " minutes\n";
    cout << "Total Q : " << quiz["questions"].size() << "\n";
    cout << "---------------------------------\n";
    cout << "Press Enter to begin..."; cin.ignore(); cin.get();

    Attempt attempt(user.getUserId(), user.getName(), quiz["quizId"].get<int>());

    auto startTime = chrono::high_resolution_clock::now();
    int qNum = 1;
    for (auto& q : quiz["questions"]) {
        cout << "\n--- Question " << qNum++ << "/" << quiz["questions"].size() << " ---\n";
        cout << q["questionText"].get<string>() << "\n";
        auto& opts = q["options"];
        for (int i=0;i<(int)opts.size();i++)
            cout << "  " << i+1 << ") " << opts[i].get<string>() << "\n";
        int ans;
        do { cout << "Your answer (1-" << opts.size() << "): "; cin >> ans; }
        while (ans<1||ans>(int)opts.size());
        attempt.submitAnswer(q["questionId"].get<int>(), ans);
    }

    auto endTime = chrono::high_resolution_clock::now();
    attempt.setTimeTaken(chrono::duration_cast<chrono::seconds>(endTime-startTime).count());
    attempt.calculateScore(quiz);
    attempt.generateFeedback();
    attempt.saveAttempt();

    Leaderboard::getInstance().update(
        user.getUserId(), user.getName(),
        quiz["quizId"].get<int>(), attempt.getScore());
    cout << "Result saved!\n";
}

void userDashboard(User& user) {
    while (true) {
        printBanner("User Dashboard - " + user.getName());
        cout << "1. View Available Quizzes\n2. View Upcoming Quizzes\n"
             << "3. Take Quiz\n4. View Past Attempts\n5. Leaderboard\n6. Logout\n\nChoice: ";
        int ch; cin >> ch;
        switch(ch) {
            case 1: user.viewAvailableQuizzes(); break;
            case 2: user.viewUpcomingQuizzes();  break;
            case 3: takeQuiz(user);              break;
            case 4: user.viewPastAttempts();     break;
            case 5: {
                cout << "\n1. Global Leaderboard\n2. Quiz Leaderboard\nChoice: ";
                int sub; cin >> sub;
                if (sub==1) Leaderboard::getInstance().displayGlobal();
                else {
                    int qid; cout<<"Enter Quiz ID: "; cin>>qid;
                    Leaderboard::getInstance().displayByQuiz(qid);
                }
                break;
            }
            case 6: user.logout(); return;
            default: cout << "Invalid choice.\n";
        }
        cout << "\nPress Enter to continue..."; cin.ignore(); cin.get();
    }
}

void adminDashboard(Admin& admin) {
    while (true) {
        printBanner("Admin Dashboard - " + admin.getName());
        cout << "1. Create Quiz\n2. Schedule Quiz\n3. Add Questions\n"
             << "4. Edit Quiz\n5. Delete Quiz\n6. View Analytics\n"
             << "7. Create New Admin\n8. View All Quizzes\n"
             << "9. Reload Prebuilt Quizzes\n10. Logout\n\nChoice: ";
        int ch; cin >> ch;
        switch(ch) {
            case 1:  admin.createQuiz();                  break;
            case 2:  admin.scheduleQuiz();                break;
            case 3:  admin.addQuestion();                 break;
            case 4:  admin.editQuiz();                    break;
            case 5:  admin.deleteQuiz();                  break;
            case 6:  admin.viewAnalytics();               break;
            case 7:  admin.createNewAdmin();              break;
            case 8:  admin.viewQuizzes();                 break;
            case 9:  QuizFactory::loadPrebuiltQuizzes();  break;
            case 10: admin.logout(); return;
            default: cout << "Invalid choice.\n";
        }
        cout << "\nPress Enter to continue..."; cin.ignore(); cin.get();
    }
}

int main() {
    srand((unsigned)time(nullptr));
    QuizFactory::loadPrebuiltQuizzes();

    while (true) {
        printBanner("Quiz Application");
        cout << "1. User Register\n2. User Login\n3. Admin Login\n4. Exit\n\nChoice: ";
        int choice; cin >> choice;

        if (choice == 1) {
            User user;
            string n, p;
            cout << "\n--- Register ---\n";
            cout << "Enter Username: "; cin >> n;
            cout << "Enter Password: "; cin >> p;
            user.setName(n); user.setEmail(n); user.setPassword(p);
            user.registerUser();

        } else if (choice == 2) {
            User user;
            string uname, pass;
            cout << "\n--- User Login ---\n";
            cout << "Enter Username: "; cin >> uname;
            cout << "Enter Password: "; cin >> pass;
            if (user.login(uname, pass)) {
                if (user.getRole()=="admin"||user.getRole()=="Admin")
                    cout << "This is an admin account. Use Admin Login.\n";
                else userDashboard(user);
            }

        } else if (choice == 3) {
            Admin admin;
            string uname, pass;
            cout << "\n--- Admin Login ---\n";
            cout << "Enter Username: "; cin >> uname;
            cout << "Enter Password: "; cin >> pass;
            if (admin.login(uname, pass)) adminDashboard(admin);

        } else if (choice == 4) {
            cout << "Goodbye!\n"; break;
        } else {
            cout << "Invalid choice.\n";
        }
        cout << "\nPress Enter to continue..."; cin.ignore(); cin.get();
    }
    return 0;
}
