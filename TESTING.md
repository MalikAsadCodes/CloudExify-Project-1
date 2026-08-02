# Testing Record — Neon Number Arena

## Verified Build

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o number_guesser
```

Result: **passed with zero compiler warnings**.

## Automated Smoke Test

Run:

```bash
./tests/run_tests.sh
```

The script works in an isolated temporary directory. It does not change the repository's included sample data. It verifies:

- strict C++17 compilation;
- loading the demo player;
- opening the player command deck;
- starting and safely abandoning a Classic round;
- opening career intelligence and achievements;
- clean logout and exit;
- persistence of version 2.0 fields; and
- creation of a match-history record.

## Functional Test Matrix

| # | Test | Expected result | Status |
|---:|---|---|:---:|
| 1 | Launch in a supported terminal | Splash and colored gateway render | Pass |
| 2 | Run with `NO_COLOR=1` | No ANSI color codes are emitted | Pass |
| 3 | Run with `CLOUDEXIFY_NO_CLEAR=1` | Screens remain visible for logs | Pass |
| 4 | Login as `demo` | Saved command deck loads | Pass |
| 5 | Use incorrect password | Access is rejected | Pass |
| 6 | Create unique account | Defaults and welcome rewards save | Pass |
| 7 | Reuse a username with different case | Duplicate is rejected | Pass |
| 8 | Enter text in a numeric menu | Error appears and input retries | Pass |
| 9 | Select each difficulty | Correct range, attempts, and base apply | Pass |
| 10 | Guess outside active range | Attempt is preserved | Pass |
| 11 | Use Classic intel | A rotating hint appears and token decreases | Pass |
| 12 | Request intel in Blackout | Request is refused | Pass |
| 13 | Win Classic | Score, XP, coins, streak, history update | Pass |
| 14 | Win Ranked | ×1.25 score and RP gain apply | Pass |
| 15 | Lose Ranked | RP decreases but never below zero | Pass |
| 16 | Win Blackout | ×1.75 score applies | Pass |
| 17 | Abandon a round | QUIT match is stored safely | Pass |
| 18 | Claim daily reward twice | First succeeds; second is locked | Pass |
| 19 | Enter daily challenge twice | Only one entry is allowed per UTC day | Pass |
| 20 | Buy tactical pack | 60 coins buy three intel tokens | Pass |
| 21 | Open coach report | Record, RP, progress, recommendation display | Pass |
| 22 | Open leaderboard | Score descending and attempt tie-break work | Pass |
| 23 | Unlock a milestone | Achievement stores only once | Pass |
| 24 | Restart application | Version 2.0 career fields reload | Pass |
| 25 | Admin searches player | Correct profile and career values display | Pass |
| 26 | Admin delete cancellation | No data changes | Pass |
| 27 | Admin economy reset | All balances become 150 | Pass |
| 28 | Exit normally | All data saves and process returns 0 | Pass |

## Sample-State Note

The included accounts and scores are fictional demonstration data. Destructive admin tests should be performed on a copied `data/` folder; the automated test already follows this rule.
