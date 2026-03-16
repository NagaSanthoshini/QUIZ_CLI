#pragma once

#include "../include/json.hpp"
#include <fstream>
#include <set>
#include <iostream>
using json = nlohmann::json;
using namespace std;

class QuizLoader {
public:
    
    void loadPrebuilt() {
        ifstream catFile("data/categories.json");
        if (!catFile.is_open()) { cout << "[Warning] categories.json not found.\n"; return; }
        json catData; catFile >> catData; catFile.close();

        json quizzes = loadQuizzes();
        set<string> existing;
        for (auto& q : quizzes) existing.insert(q["title"].get<string>());

        int added = 0;
        for (auto& cat : catData["categories"]) {
            string catName = cat["name"].get<string>();
            for (auto& topic : cat["topics"]) {
                string topicName = topic["name"].get<string>();
                string title     = catName + " - " + topicName;
                if (existing.count(title)) continue;

             
                quizzes.push_back(buildQuiz(cat, topic, catName, topicName, title));
                existing.insert(title);
                added++;
            }
        }
        if (added > 0) {
            saveQuizzes(quizzes);
            cout << "[Info] Loaded " << added << " prebuilt quizzes.\n";
        }
    }

private:
    json loadQuizzes() {
        ifstream in("data/quizzes.json");
        if (!in.is_open()) return json::array();
        if (in.peek() == ifstream::traits_type::eof()) return json::array();
        json d; in >> d; return d;
    }
    void saveQuizzes(const json& d) {
        ofstream out("data/quizzes.json"); out << d.dump(4);
    }

   
    json buildQuiz(const json& cat, const json& topic,
                   const string& catName, const string& topicName,
                   const string& title) {
        json questions = json::array();
        int qIdx = 1;
        for (auto& q : topic["questions"]) {
            int answerId = q["answer_id"].get<int>();
            int correctIdx = 1, idx = 1;
            for (auto& opt : q["options"]) {
                if (opt["id"].get<int>() == answerId) { correctIdx = idx; break; }
                idx++;
            }
            json opts = json::array();
            for (auto& opt : q["options"]) opts.push_back(opt["text"].get<string>());
            questions.push_back({{"questionId",qIdx},{"questionText",q["text"].get<string>()},
                {"options",opts},{"correctAnswer",correctIdx},{"marks",1}});
            qIdx++;
        }
        int quizId = cat["id"].get<int>() * 100 + topic["id"].get<int>();
        return {{"quizId",quizId},{"category",catName},{"subCategory",topicName},
                {"title",title},{"description","Preloaded: "+topicName},
                {"duration",10},{"createdBy",0},{"scheduledTime",""},
                {"source","preloaded"},{"questions",questions}};
    }
};
