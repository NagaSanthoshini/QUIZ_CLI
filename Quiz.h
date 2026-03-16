#pragma once

#include "Question.h"
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class Quiz {
private:
    int            quizId;
    string         category;
    string         subCategory;
    string         title;
    string         description;
    int            duration;
    int            createdBy;
    string         scheduledTime;
    vector<Question> questions;   // Composition

public:
    Quiz(int id, const string& cat, const string& sub,
         const string& t, const string& desc,
         int dur, int creator, const string& sched = "")
        : quizId(id), category(cat), subCategory(sub),
          title(t), description(desc), duration(dur),
          createdBy(creator), scheduledTime(sched) {}

    // Getters
    int    getId()            const { return quizId; }
    string getCategory()      const { return category; }
    string getSubCategory()   const { return subCategory; }
    string getTitle()         const { return title; }
    string getDescription()   const { return description; }
    int    getDuration()      const { return duration; }
    string getScheduledTime() const { return scheduledTime; }
    const vector<Question>& getQuestions() const { return questions; }

    // Setters
    void setTitle(const string& t)         { title = t; }
    void setDescription(const string& d)   { description = d; }
    void setDuration(int d)                { duration = d; }
    void setScheduledTime(const string& s) { scheduledTime = s; }

    void addQuestion(const Question& q) { questions.push_back(q); }
    void removeQuestion(int id) {
        questions.erase(
            remove_if(questions.begin(), questions.end(),
                [id](const Question& q){ return q.getId() == id; }),
            questions.end());
    }
};
