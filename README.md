# Quiz Application (v3)

A command-line quiz application built in C++ that supports user registration, quiz management, timed quizzes, scoring, leaderboards, and admin controls. All data is stored in JSON files — no database required.

---

## Table of Contents

- [Project Overview](#project-overview)
- [Features](#features)
- [Project Structure](#project-structure)
- [How to Build and Run](#how-to-build-and-run)
- [How Data is Stored](#how-data-is-stored)
- [User Flow](#user-flow)
- [Admin Flow](#admin-flow)
- [OOP Concepts Used](#oop-concepts-used)
- [SOLID Principles Applied](#solid-principles-applied)
- [Design Patterns Used](#design-patterns-used)
- [Class Overview](#class-overview)
- [Default Login Credentials](#default-login-credentials)
- [Badge System](#badge-system)
- [Scheduled Quiz Behaviour](#scheduled-quiz-behaviour)

---

## Project Overview

This is a fully functional CLI-based quiz system where:

- **Users** can register, log in, take quizzes, view results with a review of correct/wrong answers, see their past attempts, and check leaderboards.
- **Admins** can create quizzes, add questions, edit, delete, schedule quizzes, view analytics, and create new admin accounts.
- **Prebuilt quizzes** are automatically loaded from `categories.json` on startup using a Factory pattern — no manual entry needed.

---

## Features

### User Features
- Register with a username and password
- Login with credential validation
- View all currently available quizzes
- View upcoming scheduled quizzes (future-only filter)
- Take a quiz with a live timer (using `chrono`)
- See score, correct/incorrect count, time taken, and a badge after completion
- Optional post-quiz review showing `[OK]` / `[XX]` for each answer
- View personal attempt history
- View global leaderboard and per-quiz leaderboard

### Admin Features
- Login with role-based access (role must be `admin`)
- Create new quizzes with category, title, description, duration
- Add questions to any existing quiz
- Edit quiz title, description, or duration
- Delete a quiz
- Schedule a quiz with a specific date and time (`YYYY-MM-DD HH:MM`)
- View all quizzes with question count and schedule status
- View analytics — attempt count, average score, top score per quiz
- Create new admin accounts
- Reload prebuilt quizzes from `categories.json` without restarting

---

## Project Structure

```
quiz_app_v3/
│
├── Makefile
│
├── include/
│   └── json.hpp              # nlohmann JSON library (header-only)
│
├── src/
│   ├── IAccount.h            # Abstract base class for User and Admin
│   ├── User.h / User.cpp     # User class — extends IAccount
│   ├── Admin.h / Admin.cpp   # Admin class — extends IAccount
│   ├── Question.h            # Question data model (header-only)
│   ├── Quiz.h                # Quiz data model with composition
│   ├── Attempt.h / Attempt.cpp  # Quiz attempt engine
│   ├── Leaderboard.h / Leaderboard.cpp  # Singleton leaderboard
│   ├── QuizFactory.h         # Factory for loading prebuilt quizzes
│   └── main.cpp              # Entry point and menu controller
│
└── data/
    ├── categories.json       # Source of prebuilt quiz content
    ├── quizzes.json          # All quizzes (generated + admin-created)
    ├── users.json            # All registered user accounts
    ├── attempts.json         # All quiz attempt records
    └── leaderboard.json      # Best scores per user per quiz
```

---

## How to Build and Run

### Requirements
- g++ with C++17 support
- Works on Windows (MinGW), Linux, and macOS

### Build

```bash
# Using Makefile
make

# Or manually with g++
g++ -std=c++17 -I./include -I./src src/main.cpp src/User.cpp src/Admin.cpp src/Attempt.cpp src/Leaderboard.cpp -o quiz_app
```

### Run

```bash
# Linux / macOS
./quiz_app

# Windows
./quiz_app.exe
```

### Clean

```bash
make clean
```

---

## How Data is Stored

There is no database. All data lives in four JSON files inside the `data/` folder. Every read/write operation loads the file into memory, updates it, and writes the whole file back.

### `users.json`
Stores all registered accounts.
```json
[
  {
    "userId": 8401,
    "name": "naga",
    "email": "naga",
    "password": "123",
    "role": "User"
  }
]
```

### `quizzes.json`
Stores all quizzes and their questions. Populated automatically from `categories.json` on startup, and by admin-created quizzes.
```json
[
  {
    "quizId": 101,
    "category": "Programming",
    "subCategory": "C++",
    "title": "Programming - C++",
    "duration": 10,
    "scheduledTime": "",
    "questions": [
      {
        "questionId": 1,
        "questionText": "Which is the correct way to declare a pointer in C++?",
        "options": ["int *p;", "int p;", "int &p;", "pointer<int> p;"],
        "correctAnswer": 1,
        "marks": 1
      }
    ]
  }
]
```

### `attempts.json`
Records every quiz attempt ever made.
```json
[
  {
    "userId": 8401,
    "username": "naga",
    "quizId": 101,
    "score": 5,
    "correct": 5,
    "incorrect": 2,
    "timeTaken": 142,
    "answers": [
      { "questionId": 1, "chosen": 1 }
    ]
  }
]
```

### `leaderboard.json`
Stores the best score per user per quiz. Only updated if the new score is higher than the existing one.
```json
[
  {
    "userId": 8401,
    "username": "naga",
    "quizId": 101,
    "score": 5
  }
]
```

---

## User Flow

```
Launch App
    │
    ├── Register → enter username + password → saved to users.json
    │
    ├── Login    → validate credentials → User Dashboard
    │                  │
    │                  ├── View Available Quizzes  (hides future-scheduled quizzes)
    │                  ├── View Upcoming Quizzes   (shows only future-scheduled)
    │                  ├── Take Quiz
    │                  │      ├── Select Category → Select Topic
    │                  │      ├── Timer starts (chrono)
    │                  │      ├── Answer each question
    │                  │      ├── Timer stops → Score calculated
    │                  │      ├── Show result + badge
    │                  │      ├── Optional review with [OK]/[XX]
    │                  │      └── Save attempt + update leaderboard
    │                  ├── View Past Attempts
    │                  ├── Leaderboard (global or per-quiz)
    │                  └── Logout
    │
    └── Exit
```

---

## Admin Flow

```
Admin Login → validate credentials + check role = admin → Admin Dashboard
    │
    ├── Create Quiz         → prompts details → saves to quizzes.json
    ├── Add Questions       → select quiz ID → add Q + options + correct answer
    ├── Edit Quiz           → update title / description / duration
    ├── Delete Quiz         → remove by ID
    ├── Schedule Quiz       → set scheduledTime (YYYY-MM-DD HH:MM)
    ├── View Analytics      → attempts count, avg score, top score per quiz
    ├── Create New Admin    → saves new user with role = admin
    ├── View All Quizzes    → shows ID, title, category, questions, schedule
    ├── Reload Prebuilt     → re-runs QuizFactory (safe, no duplicates)
    └── Logout
```

---

## OOP Concepts Used

| Concept | Where | How |
|---|---|---|
| Abstraction | `IAccount.h` | Pure virtual `login()` and `logout()` define a contract without implementation |
| Inheritance | `User`, `Admin` | Both extend `IAccount`, sharing `userId`, `name`, `role` fields |
| Polymorphism | `login()`, `logout()` | Each subclass overrides with its own logic — User checks role=User, Admin checks role=admin |
| Encapsulation | All classes | Every field is `private`, accessed only through getters and setters |
| Composition | `Quiz` owns `Question` | `vector<Question>` inside Quiz — Questions cannot exist without their Quiz |
| Constructor | `Question`, `Quiz`, `Attempt` | All fields initialised at object creation, no half-built objects |
| Lambda | `Quiz::removeQuestion()` | `[id](const Question& q){ return q.getId() == id; }` used with `remove_if` |

---

## SOLID Principles Applied

| Principle | Applied Where | Explanation |
|---|---|---|
| **S** — Single Responsibility | Every class | `User` only handles user operations, `QuizFactory` only builds quizzes, `Leaderboard` only manages rankings |
| **O** — Open/Closed | `QuizFactory` | To add a new quiz source, extend the factory — never edit existing methods |
| **L** — Liskov Substitution | `User`, `Admin` | Both can safely replace an `IAccount*` pointer without breaking behaviour |
| **I** — Interface Segregation | `IAccount` | Only `login()` and `logout()` in the base — no class forced to implement irrelevant methods |
| **D** — Dependency Inversion | `User`, `Admin` | Use `loadJson()` helper abstraction rather than hardcoded `ifstream` everywhere |

---

## Design Patterns Used

### Singleton — `Leaderboard`
Only one Leaderboard instance exists for the entire application. The constructor is `private`. Access is only through `Leaderboard::getInstance()`. Prevents multiple objects conflicting over the same file.

```cpp
// Usage anywhere in the code
Leaderboard::getInstance().update(userId, username, quizId, score);
Leaderboard::getInstance().displayGlobal();
```

### Factory — `QuizFactory`
Centralises the creation of Quiz objects from raw `categories.json` data. The conversion logic (resolving `answer_id` to index, flattening options) lives in one place. Called on startup and via admin reload.

```cpp
// Usage
QuizFactory::loadPrebuiltQuizzes();  // no object needed — all static
```

---

## Class Overview

| Class | File | Role | Pattern/Principle |
|---|---|---|---|
| `IAccount` | `IAccount.h` | Abstract base for User and Admin | Abstraction, Inheritance base |
| `User` | `User.h/.cpp` | User auth + user dashboard actions | Inherits IAccount, Polymorphism |
| `Admin` | `Admin.h/.cpp` | Admin auth + quiz management | Inherits IAccount, Polymorphism |
| `Question` | `Question.h` | Single question data model | Encapsulation, Constructor |
| `Quiz` | `Quiz.h` | Quiz data model, owns Questions | Composition, Encapsulation |
| `Attempt` | `Attempt.h/.cpp` | Records and scores one quiz session | Single Responsibility |
| `Leaderboard` | `Leaderboard.h/.cpp` | Global ranking management | Singleton Pattern |
| `QuizFactory` | `QuizFactory.h` | Converts categories.json to quizzes | Factory Pattern |

---

## Default Login Credentials

These accounts are pre-loaded in `users.json`:

| Username | Password | Role |
|---|---|---|
| `naga` | `123` | User |
| `nagasanthu` | `123` | Admin |

---

## Badge System

Badges are awarded after every quiz based on time taken and score:

| Badge | Condition |
|---|---|
| Perfect Score | All answers correct |
| Lightning Fast | Completed in under 60 seconds |
| Speed Star | Completed in under 3 minutes |
| Quick Thinker | Completed in under 5 minutes |
| Quiz Enthusiast | All other cases |

---

## Scheduled Quiz Behaviour

| Scenario | Available Quizzes | Take Quiz | Upcoming Quizzes |
|---|---|---|---|
| No `scheduledTime` set | Shown | Can take | Not shown |
| `scheduledTime` is in the future | Hidden | Blocked | Shown |
| `scheduledTime` has already passed | Shown | Can take | Not shown |

This ensures users cannot take a quiz before its scheduled release time. The check uses `time(nullptr)` compared against the parsed `scheduledTime` string (`YYYY-MM-DD HH:MM`).

---

## Prebuilt Quiz Topics

Loaded automatically from `categories.json` on startup:

| Category | Topics |
|---|---|
| Programming | C++, Java, C |
| General Knowledge | History, Civics |

Each topic has 7 questions with 4 options each.

---

## Notes

- Passwords are stored in plain text in `users.json`. For production use, hashing should be applied.
- The `json.hpp` file is the single-header [nlohmann/json](https://github.com/nlohmann/json) library (MIT License).
- All file paths are relative to the directory where the executable is run. Always run from the project root so `data/` is found correctly.
