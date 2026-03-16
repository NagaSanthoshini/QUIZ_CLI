#include "User.h"
#include "../include/json.hpp"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <ctime>
#include <cstdlib>
using namespace std;
using json = nlohmann::json;

static int genId() { return 1000 + rand() % 9000; }

static json loadJson(const string& path) {
    ifstream in(path);
    if (!in.is_open() || in.peek() == ifstream::traits_type::eof())
        return json::array();
    json d; in >> d; return d;
}

static void saveJson(const string& path, const json& data) {
    ofstream out(path); out << data.dump(4);
}

static time_t parseTime(const string& s) {
    struct tm t = {};
    if (sscanf(s.c_str(), "%d-%d-%d %d:%d",
        &t.tm_year,&t.tm_mon,&t.tm_mday,&t.tm_hour,&t.tm_min) != 5) return -1;
    t.tm_year -= 1900; t.tm_mon -= 1; t.tm_isdst = -1;
    return mktime(&t);
}

void User::registerUser() {
    json users = loadJson("data/users.json");
    for (auto& u : users)
        if (u["email"] == email) { cout << "Username already exists.\n"; return; }

    int newId = genId();
    users.push_back({{"userId",newId},{"name",name},{"email",email},
                     {"password",password},{"role","User"}});
    saveJson("data/users.json", users);
    cout << "Registration successful! Your User ID: " << newId << "\n";
}

bool User::login(const string& mail, const string& pass) {
    json users = loadJson("data/users.json");
    for (auto& u : users) {
        if (u["email"] == mail && u["password"] == pass) {
            userId   = u["userId"].get<int>();
            name     = u["name"].get<string>();
            role     = u["role"].get<string>();
            email    = mail;
            password = pass;
            cout << "Login successful! Welcome, " << name << "!\n";
            return true;
        }
    }
    cout << "Invalid username or password.\n";
    return false;
}

void User::logout() { cout << "Goodbye, " << name << "!\n"; }

void User::viewAvailableQuizzes() const {
    json quizzes = loadJson("data/quizzes.json");
    time_t now   = time(nullptr);

    cout << "\n===== Available Quizzes =====\n";
    cout << left << setw(8)<<"ID" << setw(30)<<"Title"
         << setw(20)<<"Category" << "SubCategory\n";
    cout << string(70,'-') << "\n";

    bool found = false;
    for (auto& q : quizzes) {
        string st = q.value("scheduledTime","");

       
        if (!st.empty()) {
            time_t scheduled = parseTime(st);
            if (scheduled != -1 && scheduled > now)
                continue;
        }

        cout << left << setw(8)  << q["quizId"].get<int>()
             << setw(30) << q["title"].get<string>()
             << setw(20) << q["category"].get<string>()
             << q["subCategory"].get<string>() << "\n";
        found = true;
    }
    if (!found) cout << "No quizzes available right now.\n";
}

void User::viewUpcomingQuizzes() const {
    json quizzes = loadJson("data/quizzes.json");
    time_t now   = time(nullptr);

    cout << "\n===== Upcoming Quizzes =====\n";
    cout << left << setw(8)<<"ID" << setw(30)<<"Title" << "Scheduled Time\n";
    cout << string(60,'-') << "\n";

    bool found = false;
    for (auto& q : quizzes) {
        string st = q.value("scheduledTime","");
        if (st.empty()) continue;
        time_t scheduled = parseTime(st);
        if (scheduled == -1 || scheduled <= now) continue; 

        cout << left << setw(8) << q["quizId"].get<int>()
             << setw(30) << q["title"].get<string>() << st << "\n";
        found = true;
    }
    if (!found) cout << "No upcoming scheduled quizzes.\n";
}

void User::viewPastAttempts() const {
    json attempts = loadJson("data/attempts.json");
    cout << "\n===== Your Past Attempts =====\n";
    cout << left << setw(10)<<"Quiz ID" << setw(10)<<"Score"
         << setw(12)<<"Correct" << "Time Taken\n";
    cout << string(50,'-') << "\n";
    bool found = false;
    for (auto& a : attempts) {
        if (a["userId"].get<int>() == userId) {
            long long t = a.value("timeTaken",0LL);
            cout << left << setw(10) << a["quizId"].get<int>()
                 << setw(10) << a["score"].get<int>()
                 << setw(12) << a["correct"].get<int>()
                 << t/60 << "m " << t%60 << "s\n";
            found = true;
        }
    }
    if (!found) cout << "You haven't attempted any quiz yet.\n";
}
