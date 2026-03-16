#pragma once

#include <string>
using namespace std;

class IBadgeStrategy {
public:
    virtual ~IBadgeStrategy() {}
    virtual string getBadge(long long timeSecs, int score, int total) const = 0;
};


class TimeBadgeStrategy : public IBadgeStrategy {
public:
    string getBadge(long long timeSecs, int score, int total) const override {
        if (score == total)      return "Perfect Score";
        if (timeSecs < 60)       return "Lightning Fast";
        if (timeSecs < 180)      return "Speed Star";
        if (timeSecs < 300)      return "Quick Thinker";
        return "Quiz Enthusiast";
    }
};


class ScoreBadgeStrategy : public IBadgeStrategy {
public:
    string getBadge(long long timeSecs, int score, int total) const override {
        if (total == 0) return "Participant";
        double pct = (double)score / total * 100.0;
        if (pct == 100) return "Perfect Score";
        if (pct >= 80)  return "Excellence Award";
        if (pct >= 60)  return "Good Performance";
        if (pct >= 40)  return "Keep Practising";
        return "Better Luck Next Time";
    }
};
