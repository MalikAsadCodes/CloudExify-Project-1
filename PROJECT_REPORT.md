# Project Report — Neon Number Arena

## 1. Executive Summary

Neon Number Arena is the enhanced submission for CloudExify Month 1 Project 1. The required number-guessing exercise was redesigned as a competitive console game with a coherent visual identity, persistent career progression, daily engagement, performance analytics, economy, ranking, achievements, and administrative control. The final program remains based on foundational C++ techniques and can be explained function by function.

## 2. Problem and Objectives

A basic number guesser demonstrates random numbers, loops, conditions, and input. On its own, however, it has little replay value and does not demonstrate file handling, structured records, validation, or analytical thinking. This project therefore had six objectives:

1. implement correct and safe guessing gameplay;
2. create a polished, navigable console experience;
3. persist player careers and competitive results;
4. add fair scoring, rewards, rating, and progression;
5. provide useful feedback and performance insight; and
6. remain portable, testable, and beginner-explainable.

## 3. Functional Design

The application is divided into the following functional areas:

- gateway, account creation, login, and player settings;
- player command deck and career identity;
- Classic Scan, Ranked Duel, Blackout, and Daily Challenge gameplay;
- difficulty selection and attempt management;
- intel market and rotating hint scans;
- XP, levels, ranks, titles, coins, rating, streaks, and achievements;
- leaderboard, personal history, telemetry, and coach report; and
- admin registry, search, deletion, resets, and global statistics.

## 4. Interface Design

ANSI escape sequences provide a consistent cyan, purple, green, yellow, and red theme. `printHeader` clears the previous page and renders the current workspace. Reusable helpers render menu items, notices, cards, and progress bars. Windows virtual-terminal processing is enabled conditionally, while Linux and macOS terminals use ANSI support directly. `NO_COLOR` and `CLOUDEXIFY_NO_CLEAR` provide accessible and CI-friendly output.

## 5. Data Design

Four plain structs group related values. Vectors hold collections of players, scores, and matches. Four readable text files use explicit `BEGIN_*` and `END_*` markers with labeled key-value fields. Format version 2.0 adds Arena Rating, lifetime hints, lifetime rewards, daily reward state, daily challenge state, and neon-effect preference while preserving compatibility with earlier sample records.

## 6. Main Algorithms

### Random target

The random generator is seeded once at application startup. A target is generated inside the selected difficulty range. The daily target instead uses a stable arithmetic formula based on the UTC day, ensuring every player receives the same target on that day.

### Score and rating

The score combines the difficulty base, remaining-attempt bonus, streak bonus, intel penalty, and mode multiplier. Ranked wins add RP based on remaining attempts; ranked losses deduct a smaller fixed amount without allowing negative rating.

### Hint rotation

Each intel token advances through parity, half-range, divisibility-by-three, and ten-number precision scans. This prevents repeated hints from returning identical information.

### Bubble sort

The leaderboard is ordered from highest to lowest score. Fewer attempts break equal-score ties. Bubble sort is retained intentionally because it is part of the beginner algorithm scope.

### Progression

Every 100 XP adds one level. Conditional level ranges map the player to one of eight ranks and titles. Achievement checks evaluate game, economy, rating, streak, and live-event milestones.

### Career recommendation

The coach report calculates overall win rate, extracts the signed-in player's ranked record from match history, and chooses a recommendation based on experience and performance.

## 7. Validation and Reliability

All interactive input is read as a complete line and validated through a string stream. Invalid menus, non-numeric guesses, and out-of-range guesses are rejected without corrupting input state. Duplicate usernames are blocked, coin balances cannot be overspent, intel restrictions are enforced by mode, and all major changes autosave.

## 8. Testing and Delivery Quality

The program compiles under C++17 with `-Wall -Wextra -pedantic` and no warnings. Manual cases cover accounts, gameplay modes, scoring, rating, daily locks, economy, achievements, persistence, admin controls, and invalid input. An automated smoke test compiles and drives an isolated real session. A GitHub Actions workflow runs the same test on every push and pull request.

## 9. Limitations and Future Work

This is intentionally an offline learning project. Passwords are readable demo values, files do not support concurrent writers, and the daily clock depends on the local machine's UTC epoch. A production version would use password hashing, transactional database storage, secure server time, multiplayer APIs, and cryptographically secure randomness.

## 10. Conclusion

The final solution fulfills the original guessing-game objective while demonstrating substantially broader software thinking: interface consistency, persistent state, competition design, analytics, validation, portability, automated verification, and honest documentation. It is feature-rich without hiding the foundational C++ concepts the internship is intended to assess.
