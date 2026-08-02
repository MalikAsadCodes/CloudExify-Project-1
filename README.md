# CloudExify Project 1 — Neon Number Arena

> CloudExify C++ Internship Program · Month 1 · Project 1  
> Repository name: `CloudExify-Project-1`

Neon Number Arena transforms the classic number-guesser assignment into a polished competitive console game. It combines validated guessing logic with persistent player careers, three game modes, four difficulty tiers, ranked rating, daily live events, rewards, achievements, performance coaching, leaderboards, match history, and administration.

The experience is still explainable at beginner level: the gameplay and storage logic use functions, conditions, loops, strings, plain structs, vectors, and text files. No custom classes, inheritance, databases, external frameworks, or manual memory management are required.

## Why This Submission Stands Out

- A complete cyan/purple neon console theme using portable ANSI color codes.
- Clear-screen navigation gives every menu a focused application-like layout.
- Cross-platform terminal setup for Windows, Linux, and macOS.
- A real progression loop: XP, levels, ranks, titles, coins, intel tokens, streaks, and rating.
- One shared deterministic challenge and one login reward per UTC day.
- Ranked wins and losses update a persistent Arena Rating (RP).
- Four rotating intel scans: parity, half-range, divisibility, and precision zone.
- A personal coach analyzes results and recommends the next action.
- Persistent accounts, leaderboard, match archive, settings, and admin controls.
- Strict warning-free C++17 build, automated smoke test, CMake, and GitHub Actions CI.

## Feature Map

| Area | Included features |
|---|---|
| Core game | Random target, safe numeric input, range checks, attempt meter, high/low feedback, proximity scanner |
| Modes | Classic Scan, Ranked Duel, Blackout, Daily Shared Target |
| Difficulty | Easy, Medium, Hard, Extreme |
| Competition | Score multipliers, RP rating, top-10 leaderboard, tie-break by attempts, streak bonus |
| Career | Accounts, XP, levels, eight ranks, titles, profile, lifetime telemetry |
| Economy | Coins, intel tokens, single purchase, tactical bundle, daily reward cache |
| Intelligence | Four rotating hints, coach report, difficulty recommendation, match archive |
| Engagement | 12 achievements, one daily challenge, one daily reward, progress bars |
| Safety | Complete-line input, duplicate checks, readable versioned storage, autosave |
| Operations | Player registry, search, delete, economy reset, leaderboard reset, global telemetry |
| Developer quality | Strict compiler flags, CMake, automated smoke test, GitHub CI, documented test matrix |

## Screenshots

### Gateway

![Neon Number Arena gateway](screenshots/01-main-menu.png)

### Player Command Deck

![Player command deck](screenshots/02-player-dashboard.png)

### Global Arena Leaderboard

![Global arena leaderboard](screenshots/03-leaderboard.png)

### Career Intelligence

![Career intelligence coach report](screenshots/04-player-profile.png)

### Daily Challenge Gameplay

![Daily shared-target victory](screenshots/05-gameplay-win.png)

## Quick Start

Run commands from the repository root so the program can find `data/`.

### Windows

Double-click `build.bat`, or run:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o number_guesser.exe
./number_guesser.exe
```

### Linux or macOS

```bash
chmod +x build.sh
./build.sh
```

### CMake

```bash
cmake -S . -B build
cmake --build build
./build/number_guesser
```

## Demo Access

| Role | Username | Password |
|---|---|---|
| Player | `demo` | `demo123` |
| Player | `malik` | `malik123` |
| Admin | `admin` | `CloudExify123` |

These are fictional public demonstration credentials. Passwords are deliberately stored in readable text only because this is an offline beginner project; production authentication must use salted password hashing and a secure database.

## Game Rules

During a round:

- enter a number inside the active range to guess;
- enter `0` to use one intel token when the mode permits it;
- enter `-1` to abandon the round;
- invalid and out-of-range input never consumes an attempt.

### Mode Multipliers

| Mode | Feedback | Intel | Score multiplier | Rating |
|---|---|---:|---:|---:|
| Classic Scan | Direction + proximity | Yes | ×1.00 | No change |
| Ranked Duel | Direction | Yes | ×1.25 | Win/loss changes RP |
| Blackout | No direction | No | ×1.75 | No change |
| Daily Shared Target | Direction + proximity | No | Fixed daily rewards | No change |

### Difficulty Tiers

| Tier | Range | Attempts | Base score |
|---|---:|---:|---:|
| Easy | 1–50 | 10 | 100 |
| Medium | 1–100 | 8 | 250 |
| Hard | 1–500 | 6 | 500 |
| Extreme | 1–1000 | 5 | 1000 |

### Career Ranks

| Level | Rank | Title |
|---:|---|---|
| 1–2 | Rookie | New Challenger |
| 3–5 | Bronze | Lucky Beginner |
| 6–8 | Silver | Skilled Guesser |
| 9–12 | Gold | Precision Hunter |
| 13–16 | Platinum | Mind Reader |
| 17–20 | Diamond | Number Hunter |
| 21–25 | Master | Guess Master |
| 26+ | Legend | Number Legend |

## Data Model

The application uses four plain records:

- `Player` — identity, career, economy, rating, live-event state, and achievements;
- `ScoreEntry` — one ranked leaderboard result;
- `HistoryEntry` — one completed, lost, or abandoned match;
- `Difficulty` — range, attempts, and base score for a selected tier.

All persistence files are human-readable and versioned:

| File | Purpose |
|---|---|
| `data/players.txt` | Accounts, progression, economy, rating, settings, achievements |
| `data/leaderboard.txt` | Sorted winning scores |
| `data/history.txt` | Match-by-match archive |
| `data/admin.txt` | Offline demonstration admin access |

## Project Structure

```text
CloudExify-Project-1/
├── .github/workflows/cpp-ci.yml
├── data/
│   ├── admin.txt
│   ├── history.txt
│   ├── leaderboard.txt
│   └── players.txt
├── screenshots/
│   ├── 01-main-menu.png
│   ├── 02-player-dashboard.png
│   ├── 03-leaderboard.png
│   ├── 04-player-profile.png
│   └── 05-gameplay-win.png
├── tests/run_tests.sh
├── CMakeLists.txt
├── main.cpp
├── build.bat
├── build.sh
├── PROJECT_REPORT.md
├── TESTING.md
└── README.md
```

## Quality Verification

Run the automated smoke test:

```bash
chmod +x tests/run_tests.sh
./tests/run_tests.sh
```

It creates an isolated temporary data copy, compiles with strict warnings, navigates through a real player session, enters and abandons a game safely, checks career and achievement screens, verifies persistence, and leaves the repository sample data unchanged.

For plain output in logs or accessibility tools:

```bash
NO_COLOR=1 CLOUDEXIFY_NO_CLEAR=1 ./number_guesser
```

## Submission Status

- [x] Correct repository name
- [x] Original C++ source included
- [x] Colored clear-screen console UI
- [x] Persistent formatted sample data
- [x] Five current application screenshots
- [x] Project report and testing evidence
- [x] Windows, Linux, macOS, and CMake build paths
- [x] Automated smoke test and GitHub CI
- [x] No generated binaries or IDE files

The folder is ready to upload directly as a public GitHub repository.
