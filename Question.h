#pragma once

#include <string>
#include <vector>
#include <iostream>
using namespace std;

class Question {
private:
    int           questionId;
    string        questionText;
    vector<string> options;
    int           correctAnswer;
    int           marks;

public:
    Question(int id, const string& text,
             const vector<string>& opts, int correct, int m)
        : questionId(id), questionText(text),
          options(opts), correctAnswer(correct), marks(m) {}

    int            getId()            const { return questionId; }
    string         getText()          const { return questionText; }
    vector<string> getOptions()       const { return options; }
    int            getCorrectAnswer() const { return correctAnswer; }
    int            getMarks()         const { return marks; }

    void displayQuestion() const {
        cout << questionText << "\n";
        for (int i = 0; i < (int)options.size(); i++)
            cout << "  " << i+1 << ") " << options[i] << "\n";
    }
};
