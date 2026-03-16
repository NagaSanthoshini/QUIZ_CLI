#pragma once

#include "../include/json.hpp"
#include <set>
#include <fstream>
#include <iostream>
using json = nlohmann::json;
using namespace std;

class QuizFactory {
private:
  
    static json buildQuiz(const json& category, const json& topic,
                          const string& catName, const string& topicName) {
        json questions = json::array();
        int qIdx = 1;
        for (auto& q : topic["questions"]) {
            int answerId   = q["answer_id"].get<int>();
            int correctIdx = 1, idx = 1;
            for (auto& opt : q["options"]) {
                if (opt["id"].get<int>() == answerId) { correctIdx = idx; break; }
                idx++;
            }
            json opts = json::array();
            for (auto& opt : q["options"])
                opts.push_back(opt["text"].get<string>());

            questions.push_back({
                {"questionId",    qIdx},
                {"questionText",  q["text"].get<string>()},
                {"options",       opts},
                {"correctAnswer", correctIdx},
                {"marks",         1}
            });
            qIdx++;
        }

        int quizId = category["id"].get<int>() * 100 + topic["id"].get<int>();
        string title = catName + " - " + topicName;

        return {
            {"quizId",        quizId},
            {"category",      catName},
            {"subCategory",   topicName},
            {"title",         title},
            {"description",   "Preloaded quiz on " + topicName},
            {"duration",      10},
            {"createdBy",     0},
            {"scheduledTime", ""},
            {"source",        "preloaded"},
            {"questions",     questions}
        };
    }

public:
  
    static void loadPrebuiltQuizzes() {
        ifstream catFile("data/categories.json");
        if (!catFile.is_open()) {
            cout << "[Warning] categories.json not found.\n"; return;
        }
        json catData; catFile >> catData; catFile.close();

      
        json quizzes = json::array();
        ifstream qFile("data/quizzes.json");
        if (qFile.is_open() && qFile.peek() != ifstream::traits_type::eof())
            qFile >> quizzes;
        qFile.close();

        set<string> existing;
        for (auto& q : quizzes)
            existing.insert(q["title"].get<string>());

        int added = 0;
        for (auto& category : catData["categories"]) {
            string catName = category["name"].get<string>();
            for (auto& topic : category["topics"]) {
                string topicName = topic["name"].get<string>();
                string title     = catName + " - " + topicName;
                if (existing.count(title)) continue;

               
                quizzes.push_back(buildQuiz(category, topic, catName, topicName));
                existing.insert(title);
                added++;
            }
        }

        if (added > 0) {
            ofstream out("data/quizzes.json");
            out << quizzes.dump(4);
            cout << "[Info] Loaded " << added
                 << " prebuilt quiz(zes) from categories.json\n";
        }
    }
};
