#include "Leaderboard.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

json Leaderboard::loadBoard() const {
    ifstream in("data/leaderboard.json");
    if (!in.is_open() || in.peek() == ifstream::traits_type::eof())
        return json::array();
    json data; in >> data; return data;
}

void Leaderboard::saveBoard(const json& board) const {
    ofstream out("data/leaderboard.json");
    out << board.dump(4);
}

void Leaderboard::update(int userId, const string& username, int quizId, int score) {
    json board = loadBoard();
    bool found = false;
    for (auto& e : board) {
        if (e["userId"] == userId && e["quizId"] == quizId) {
            if (score > e["score"].get<int>()) e["score"] = score;
            found = true; break;
        }
    }
    if (!found)
        board.push_back({{"userId",userId},{"username",username},
                         {"quizId",quizId},{"score",score}});
    saveBoard(board);
}

void Leaderboard::displayByQuiz(int quizId) const {
    json board = loadBoard();
    vector<json> entries;
    for (auto& e : board)
        if (e["quizId"] == quizId) entries.push_back(e);

    sort(entries.begin(), entries.end(), [](const json& a, const json& b){
        return a["score"].get<int>() > b["score"].get<int>();
    });

    cout << "\n===== Leaderboard (Quiz " << quizId << ") =====\n";
    cout << left << setw(6)<<"Rank" << setw(20)<<"Username" << "Score\n";
    cout << string(35,'-') << "\n";
    int rank = 1;
    for (auto& e : entries)
        cout << left << setw(6) << rank++ << setw(20)
             << e["username"].get<string>() << e["score"].get<int>() << "\n";
    if (entries.empty()) cout << "No entries yet.\n";
}

void Leaderboard::displayGlobal() const {
    json board = loadBoard();
    map<int,pair<string,int>> totals;
    for (auto& e : board) {
        int uid = e["userId"].get<int>();
        totals[uid].first   = e["username"].get<string>();
        totals[uid].second += e["score"].get<int>();
    }

    vector<pair<int,pair<string,int>>> sorted(totals.begin(), totals.end());
    sort(sorted.begin(), sorted.end(), [](auto& a, auto& b){
        return a.second.second > b.second.second;
    });

    cout << "\n===== Global Leaderboard =====\n";
    cout << left << setw(6)<<"Rank" << setw(20)<<"Username" << "Total Score\n";
    cout << string(40,'-') << "\n";
    int rank = 1;
    for (auto& [uid,p] : sorted)
        cout << left << setw(6) << rank++ << setw(20) << p.first << p.second << "\n";
    if (sorted.empty()) cout << "No entries yet.\n";
}
