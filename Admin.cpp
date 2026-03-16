#include "Admin.h"
#include "../include/json.hpp"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <map>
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

bool Admin::login(const string& mail, const string& pass) {
    json users = loadJson("data/users.json");
    for (auto& u : users) {
        if (u["email"] == mail && u["password"] == pass) {
            string r = u["role"].get<string>();
            if (r != "admin" && r != "Admin") {
                cout << "Access denied. Not an admin account.\n"; return false;
            }
            userId = u["userId"].get<int>();
            name   = u["name"].get<string>();
            role   = r;
            cout << "Admin login successful! Welcome, " << name << "!\n";
            return true;
        }
    }
    cout << "Invalid admin credentials.\n";
    return false;
}

void Admin::logout() { cout << "Admin " << name << " logged out.\n"; }

void Admin::createQuiz() {
    json quizzes = loadJson("data/quizzes.json");
    int quizId = genId();
    string cat, sub, title, desc; int dur;
    cin.ignore();
    cout << "Enter Category: ";     getline(cin,cat);
    cout << "Enter SubCategory: ";  getline(cin,sub);
    cout << "Enter Title: ";        getline(cin,title);
    cout << "Enter Description: ";  getline(cin,desc);
    cout << "Enter Duration (min): "; cin >> dur;

    quizzes.push_back({{"quizId",quizId},{"category",cat},{"subCategory",sub},
        {"title",title},{"description",desc},{"duration",dur},{"createdBy",userId},
        {"scheduledTime",""},{"source","admin"},{"questions",json::array()}});
    saveJson("data/quizzes.json", quizzes);
    cout << "Quiz created! ID: " << quizId << "\n";
}

void Admin::addQuestion() {
    int quizId; cout << "Enter Quiz ID: "; cin >> quizId;
    json quizzes = loadJson("data/quizzes.json");
    bool found = false;
    for (auto& quiz : quizzes) {
        if (quiz["quizId"].get<int>() == quizId) {
            found = true;
            int qId = (int)quiz["questions"].size() + 1;
            string qText; cin.ignore();
            cout << "Enter Question: "; getline(cin,qText);
            json opts = json::array();
            for (int i=0;i<4;i++) {
                string opt; cout<<"Option "<<i+1<<": "; getline(cin,opt);
                opts.push_back(opt);
            }
            int correct; cout<<"Correct Option (1-4): "; cin>>correct;
            quiz["questions"].push_back({{"questionId",qId},{"questionText",qText},
                {"options",opts},{"correctAnswer",correct},{"marks",1}});
            break;
        }
    }
    if (!found) { cout << "Quiz not found.\n"; return; }
    saveJson("data/quizzes.json", quizzes);
    cout << "Question added!\n";
}

void Admin::viewQuizzes() const {
    json quizzes = loadJson("data/quizzes.json");
    cout << "\n===== All Quizzes =====\n";
    cout << left << setw(8)<<"ID" << setw(25)<<"Title"
         << setw(20)<<"Category" << setw(12)<<"Questions" << "Scheduled\n";
    cout << string(75,'-') << "\n";
    for (auto& q : quizzes)
        cout << left << setw(8)  << q["quizId"].get<int>()
             << setw(25) << q["title"].get<string>()
             << setw(20) << q["category"].get<string>()
             << setw(12) << q["questions"].size()
             << q.value("scheduledTime","Not scheduled") << "\n";
}

void Admin::deleteQuiz() {
    int quizId; cout << "Enter Quiz ID to delete: "; cin >> quizId;
    json quizzes = loadJson("data/quizzes.json");
    json updated = json::array();
    for (auto& q : quizzes) if (q["quizId"].get<int>() != quizId) updated.push_back(q);
    saveJson("data/quizzes.json", updated);
    cout << "Quiz deleted!\n";
}

void Admin::editQuiz() {
    int quizId; cout << "Enter Quiz ID to edit: "; cin >> quizId;
    json quizzes = loadJson("data/quizzes.json");
    bool found = false; cin.ignore();
    for (auto& q : quizzes) {
        if (q["quizId"].get<int>() == quizId) {
            found = true;
            cout << "1. Edit Title\n2. Edit Description\n3. Edit Duration\nChoice: ";
            int ch; cin >> ch; cin.ignore();
            if      (ch==1){ string t; cout<<"New Title: ";      getline(cin,t); q["title"]=t; }
            else if (ch==2){ string d; cout<<"New Description: ";getline(cin,d); q["description"]=d; }
            else if (ch==3){ int d;    cout<<"New Duration: ";   cin>>d; q["duration"]=d; }
            break;
        }
    }
    if (!found) { cout << "Quiz not found.\n"; return; }
    saveJson("data/quizzes.json", quizzes);
    cout << "Quiz updated!\n";
}

void Admin::scheduleQuiz() {
    int quizId; string t;
    cout << "Enter Quiz ID: "; cin >> quizId; cin.ignore();
    cout << "Enter Scheduled Time (YYYY-MM-DD HH:MM): "; getline(cin,t);
    json quizzes = loadJson("data/quizzes.json");
    for (auto& q : quizzes) if (q["quizId"].get<int>()==quizId) q["scheduledTime"]=t;
    saveJson("data/quizzes.json", quizzes);
    cout << "Scheduled for: " << t << "\n";
}

void Admin::viewAnalytics() const {
    json attempts = loadJson("data/attempts.json");
    if (attempts.empty()) { cout << "No attempt data.\n"; return; }
    map<int,vector<int>> quizScores;
    for (auto& a : attempts)
        quizScores[a["quizId"].get<int>()].push_back(a["score"].get<int>());
    cout << "\n===== Quiz Analytics =====\n";
    cout << left << setw(10)<<"Quiz ID" << setw(12)<<"Attempts"
         << setw(12)<<"Avg Score" << "Top Score\n";
    cout << string(46,'-') << "\n";
    for (auto& [qid,scores] : quizScores) {
        double avg=0; int top=0;
        for (int s : scores){ avg+=s; top=max(top,s); }
        avg /= scores.size();
        cout << left << setw(10) << qid << setw(12) << scores.size()
             << setw(12) << fixed << setprecision(1) << avg << top << "\n";
    }
}

void Admin::createNewAdmin() {
    json users = loadJson("data/users.json");
    string uname, pass; cin.ignore();
    cout << "Enter new admin username: "; getline(cin,uname);
    cout << "Enter new admin password: "; getline(cin,pass);
    for (auto& u : users) if (u["email"]==uname){ cout<<"Already exists.\n"; return; }
    int newId = genId();
    users.push_back({{"userId",newId},{"name",uname},{"email",uname},
                     {"password",pass},{"role","admin"}});
    saveJson("data/users.json", users);
    cout << "New admin created! ID: " << newId << "\n";
}
