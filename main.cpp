// CloudExify Internship - Month 1, Project 1
// Neon Number Arena
//
// Beginner-level C++ only:
// - functions
// - loops and conditions
// - strings, structs, and vectors
// - text-file input/output
// No custom classes, inheritance, databases, or manual memory management are used.

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <algorithm>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const string PLAYERS_FILE = "data/players.txt";
const string LEADERBOARD_FILE = "data/leaderboard.txt";
const string HISTORY_FILE = "data/history.txt";
const string ADMIN_FILE = "data/admin.txt";

struct Player {
    string username;
    string password;
    string displayName;
    string rank;
    string title;
    int xp;
    int level;
    int coins;
    int hintTokens;
    int wins;
    int losses;
    int bestScore;
    int bestAttempts;
    int currentStreak;
    int bestStreak;
    int totalGuesses;
    int rating;
    int totalHintsUsed;
    int totalCoinsEarned;
    int lastRewardDay;
    int lastChallengeDay;
    bool animations;
    vector<string> achievements;
};

struct ScoreEntry {
    string username;
    string difficulty;
    string mode;
    int score;
    int attempts;
    int matchId;
};

struct HistoryEntry {
    int matchId;
    string username;
    string difficulty;
    string mode;
    string result;
    int attempts;
    int score;
    int secretNumber;
};

struct Difficulty {
    string name;
    int maximumNumber;
    int maximumAttempts;
    int basePoints;
};

vector<Player> players;
vector<ScoreEntry> leaderboard;
vector<HistoryEntry> matchHistory;

string adminUsername = "admin";
string adminPassword = "CloudExify123";
int currentPlayerIndex = -1;

bool colorsEnabled = true;
bool clearEnabled = true;

const string RESET = "\033[0m";
const string BOLD = "\033[1m";
const string DIM = "\033[2m";
const string CYAN = "\033[96m";
const string BLUE = "\033[94m";
const string PURPLE = "\033[95m";
const string GREEN = "\033[92m";
const string YELLOW = "\033[93m";
const string RED = "\033[91m";
const string WHITE = "\033[97m";
const string GRAY = "\033[90m";

// --------------------------- BASIC HELPERS ---------------------------

string repeatCharacter(char character, int amount) {
    return string(amount, character);
}

string padRight(string text, int width) {
    if ((int)text.size() >= width) return text.substr(0, width);
    return text + string(width - text.size(), ' ');
}

string centerText(string text, int width) {
    if ((int)text.size() >= width) return text.substr(0, width);
    int left = (width - text.size()) / 2;
    return string(left, ' ') + text + string(width - text.size() - left, ' ');
}

string paint(string text, string color) {
    if (!colorsEnabled) return text;
    return color + text + RESET;
}

void initializeTerminal() {
    colorsEnabled = (getenv("NO_COLOR") == 0);
    clearEnabled = (getenv("CLOUDEXIFY_NO_CLEAR") == 0);
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (output != INVALID_HANDLE_VALUE && GetConsoleMode(output, &mode)) {
        SetConsoleMode(output, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif
}

void clearScreen() {
    if (clearEnabled) cout << "\033[2J\033[H";
}

void menuItem(string key, string title, string detail) {
    cout << "  " << paint("[" + key + "]", CYAN + BOLD)
         << " " << paint(title, WHITE + BOLD);
    if (!detail.empty()) cout << "  " << paint(detail, GRAY);
    cout << "\n";
}

string progressBar(int value, int maximum, int width) {
    if (maximum <= 0) maximum = 1;
    value = max(0, min(value, maximum));
    int filled = value * width / maximum;
    return "[" + repeatCharacter('#', filled)
           + repeatCharacter('-', width - filled) + "]";
}

void showNotice(string label, string message, string color) {
    cout << "\n  " << paint("[" + label + "]", color + BOLD)
         << " " << message << "\n";
}

void printHeader(string title) {
    clearScreen();
    cout << paint("+========================================================================+", CYAN) << "\n";
    cout << paint("| ", CYAN) << paint(padRight("CLOUDEXIFY // NEON NUMBER ARENA", 70), PURPLE + BOLD)
         << paint(" |", CYAN) << "\n";
    cout << paint("+------------------------------------------------------------------------+", CYAN) << "\n";
    cout << "  " << paint(title, WHITE + BOLD) << "\n";
    cout << paint(repeatCharacter('-', 74), BLUE) << "\n";
}

void printSmallHeader(string title) {
    cout << "\n" << paint("  // " + title, PURPLE + BOLD) << "\n";
    cout << paint(repeatCharacter('-', 60), GRAY) << "\n";
}

void pauseScreen() {
    string unused;
    cout << "\n" << paint("  Press ENTER to continue...", GRAY);
    getline(cin, unused);
}

string readText(string prompt) {
    string value;
    cout << paint(prompt, CYAN);
    getline(cin, value);
    return value;
}

string readRequiredText(string prompt) {
    while (true) {
        string value = readText(prompt);
        if (!value.empty()) {
            return value;
        }
        showNotice("INVALID", "Input cannot be empty. Please try again.", RED);
    }
}

int readInteger(string prompt, int minimum, int maximum) {
    while (true) {
        string input = readText(prompt);
        stringstream converter(input);
        int value;
        char extra;

        if ((converter >> value) && !(converter >> extra)
            && value >= minimum && value <= maximum) {
            return value;
        }

        showNotice("INVALID", "Enter a whole number from " + to_string(minimum)
                   + " to " + to_string(maximum) + ".", RED);
    }
}

bool askYesNo(string prompt) {
    while (true) {
        string answer = readText(prompt + " (y/n): ");
        if (answer == "y" || answer == "Y") {
            return true;
        }
        if (answer == "n" || answer == "N") {
            return false;
        }
        showNotice("INVALID", "Please enter y or n.", RED);
    }
}

int textToInteger(string text, int fallbackValue) {
    stringstream converter(text);
    int value;
    char extra;
    if ((converter >> value) && !(converter >> extra)) {
        return value;
    }
    return fallbackValue;
}

string getKey(string line) {
    int position = (int)line.find('=');
    if (position < 0) {
        return "";
    }
    return line.substr(0, position);
}

string getValue(string line) {
    int position = (int)line.find('=');
    if (position < 0) {
        return "";
    }
    return line.substr(position + 1);
}

vector<string> splitText(string text, char separator) {
    vector<string> parts;
    string current;

    for (int i = 0; i < (int)text.size(); i++) {
        if (text[i] == separator) {
            if (!current.empty()) {
                parts.push_back(current);
            }
            current = "";
        } else {
            current += text[i];
        }
    }

    if (!current.empty()) {
        parts.push_back(current);
    }
    return parts;
}

string joinText(vector<string> values, char separator) {
    string result;
    for (int i = 0; i < (int)values.size(); i++) {
        if (i > 0) {
            result += separator;
        }
        result += values[i];
    }
    return result;
}

string toLowerText(string text) {
    for (int i = 0; i < (int)text.size(); i++) {
        text[i] = (char)tolower(text[i]);
    }
    return text;
}

string shortenText(string text, int width) {
    if ((int)text.size() <= width) {
        return text;
    }
    return text.substr(0, width - 3) + "...";
}

bool isValidUsername(string username) {
    if (username.size() < 3 || username.size() > 18) {
        return false;
    }

    for (int i = 0; i < (int)username.size(); i++) {
        char character = username[i];
        if (!isalnum(character) && character != '_') {
            return false;
        }
    }
    return true;
}

// --------------------------- PLAYER HELPERS ---------------------------

Player createDefaultPlayer(string username, string password, string displayName) {
    Player player = {};
    player.username = username;
    player.password = password;
    player.displayName = displayName;
    player.rank = "Rookie";
    player.title = "New Challenger";
    player.xp = 0;
    player.level = 1;
    player.coins = 150;
    player.hintTokens = 1;
    player.wins = 0;
    player.losses = 0;
    player.bestScore = 0;
    player.bestAttempts = 0;
    player.currentStreak = 0;
    player.bestStreak = 0;
    player.totalGuesses = 0;
    player.rating = 1000;
    player.totalHintsUsed = 0;
    player.totalCoinsEarned = 150;
    player.lastRewardDay = -1;
    player.lastChallengeDay = -1;
    player.animations = true;
    return player;
}

int findPlayer(string username) {
    string target = toLowerText(username);
    for (int i = 0; i < (int)players.size(); i++) {
        if (toLowerText(players[i].username) == target) {
            return i;
        }
    }
    return -1;
}

void updateRankAndTitle(int playerIndex) {
    players[playerIndex].level = 1 + players[playerIndex].xp / 100;
    int level = players[playerIndex].level;

    if (level <= 2) {
        players[playerIndex].rank = "Rookie";
        players[playerIndex].title = "New Challenger";
    } else if (level <= 5) {
        players[playerIndex].rank = "Bronze";
        players[playerIndex].title = "Lucky Beginner";
    } else if (level <= 8) {
        players[playerIndex].rank = "Silver";
        players[playerIndex].title = "Skilled Guesser";
    } else if (level <= 12) {
        players[playerIndex].rank = "Gold";
        players[playerIndex].title = "Precision Hunter";
    } else if (level <= 16) {
        players[playerIndex].rank = "Platinum";
        players[playerIndex].title = "Mind Reader";
    } else if (level <= 20) {
        players[playerIndex].rank = "Diamond";
        players[playerIndex].title = "Number Hunter";
    } else if (level <= 25) {
        players[playerIndex].rank = "Master";
        players[playerIndex].title = "Guess Master";
    } else {
        players[playerIndex].rank = "Legend";
        players[playerIndex].title = "Number Legend";
    }
}

bool hasAchievement(int playerIndex, string achievement) {
    for (int i = 0; i < (int)players[playerIndex].achievements.size(); i++) {
        if (players[playerIndex].achievements[i] == achievement) {
            return true;
        }
    }
    return false;
}

void unlockAchievement(int playerIndex, string achievement) {
    if (!hasAchievement(playerIndex, achievement)) {
        players[playerIndex].achievements.push_back(achievement);
        showNotice("ACHIEVEMENT", achievement + " unlocked!", YELLOW);
    }
}

void checkAchievements(int playerIndex, int attempts, bool won) {
    Player player = players[playerIndex];

    if (won) {
        unlockAchievement(playerIndex, "First Victory");
    }
    if (won && attempts == 1) {
        unlockAchievement(playerIndex, "Perfect Guess");
    }
    if (won && attempts <= 3) {
        unlockAchievement(playerIndex, "Sharp Shooter");
    }
    if (player.bestStreak >= 3) {
        unlockAchievement(playerIndex, "Hot Streak");
    }
    if (player.wins + player.losses >= 10) {
        unlockAchievement(playerIndex, "Experienced Player");
    }
    if (player.coins >= 500) {
        unlockAchievement(playerIndex, "Coin Collector");
    }
    if (player.level >= 5) {
        unlockAchievement(playerIndex, "Rising Star");
    }
    if (player.wins >= 10) {
        unlockAchievement(playerIndex, "Ten Wins Club");
    }
    if (player.totalGuesses >= 100) {
        unlockAchievement(playerIndex, "Century Thinker");
    }
    if (player.rating >= 1250) {
        unlockAchievement(playerIndex, "Ranked Elite");
    }
    if (player.totalHintsUsed >= 10) {
        unlockAchievement(playerIndex, "Intel Specialist");
    }
    if (player.lastChallengeDay >= 0) {
        unlockAchievement(playerIndex, "Daily Challenger");
    }
}

// --------------------------- FILE STORAGE ---------------------------

void loadPlayers() {
    players.clear();
    ifstream file(PLAYERS_FILE);
    if (!file.is_open()) {
        return;
    }

    string line;
    Player player = {};
    bool readingPlayer = false;

    while (getline(file, line)) {
        if (line == "BEGIN_PLAYER") {
            player = {};
            player.animations = true;
            player.rating = 1000;
            player.lastRewardDay = -1;
            player.lastChallengeDay = -1;
            readingPlayer = true;
        } else if (line == "END_PLAYER" && readingPlayer) {
            if (!player.username.empty()) {
                players.push_back(player);
            }
            readingPlayer = false;
        } else if (readingPlayer) {
            string key = getKey(line);
            string value = getValue(line);

            if (key == "USERNAME") player.username = value;
            else if (key == "PASSWORD") player.password = value;
            else if (key == "DISPLAY_NAME") player.displayName = value;
            else if (key == "RANK") player.rank = value;
            else if (key == "TITLE") player.title = value;
            else if (key == "XP") player.xp = textToInteger(value, 0);
            else if (key == "LEVEL") player.level = textToInteger(value, 1);
            else if (key == "COINS") player.coins = textToInteger(value, 150);
            else if (key == "HINT_TOKENS") player.hintTokens = textToInteger(value, 0);
            else if (key == "WINS") player.wins = textToInteger(value, 0);
            else if (key == "LOSSES") player.losses = textToInteger(value, 0);
            else if (key == "BEST_SCORE") player.bestScore = textToInteger(value, 0);
            else if (key == "BEST_ATTEMPTS") player.bestAttempts = textToInteger(value, 0);
            else if (key == "CURRENT_STREAK") player.currentStreak = textToInteger(value, 0);
            else if (key == "BEST_STREAK") player.bestStreak = textToInteger(value, 0);
            else if (key == "TOTAL_GUESSES") player.totalGuesses = textToInteger(value, 0);
            else if (key == "RATING") player.rating = textToInteger(value, 1000);
            else if (key == "TOTAL_HINTS_USED") player.totalHintsUsed = textToInteger(value, 0);
            else if (key == "TOTAL_COINS_EARNED") player.totalCoinsEarned = textToInteger(value, 0);
            else if (key == "LAST_REWARD_DAY") player.lastRewardDay = textToInteger(value, -1);
            else if (key == "LAST_CHALLENGE_DAY") player.lastChallengeDay = textToInteger(value, -1);
            else if (key == "ANIMATIONS" || key == "NEON_EFFECTS") player.animations = (value == "ON");
            else if (key == "ACHIEVEMENTS") player.achievements = splitText(value, '|');
        }
    }
    file.close();

    for (int i = 0; i < (int)players.size(); i++) {
        updateRankAndTitle(i);
    }
}

void savePlayers() {
    ofstream file(PLAYERS_FILE);
    if (!file.is_open()) {
        cout << "Could not save player data.\n";
        return;
    }

    file << "# CLOUDEXIFY NEON NUMBER ARENA - PLAYER DATA FILE\n";
    file << "# Format version: 2.0\n";
    file << "# Each profile is stored in one labeled record block.\n";
    file << "TOTAL_PLAYERS=" << players.size() << "\n\n";

    for (int i = 0; i < (int)players.size(); i++) {
        Player player = players[i];
        file << repeatCharacter('=', 60) << "\n";
        file << "BEGIN_PLAYER\n";
        file << "USERNAME=" << player.username << "\n";
        file << "PASSWORD=" << player.password << "\n";
        file << "DISPLAY_NAME=" << player.displayName << "\n";
        file << "RANK=" << player.rank << "\n";
        file << "TITLE=" << player.title << "\n";
        file << "XP=" << player.xp << "\n";
        file << "LEVEL=" << player.level << "\n";
        file << "COINS=" << player.coins << "\n";
        file << "HINT_TOKENS=" << player.hintTokens << "\n";
        file << "WINS=" << player.wins << "\n";
        file << "LOSSES=" << player.losses << "\n";
        file << "BEST_SCORE=" << player.bestScore << "\n";
        file << "BEST_ATTEMPTS=" << player.bestAttempts << "\n";
        file << "CURRENT_STREAK=" << player.currentStreak << "\n";
        file << "BEST_STREAK=" << player.bestStreak << "\n";
        file << "TOTAL_GUESSES=" << player.totalGuesses << "\n";
        file << "RATING=" << player.rating << "\n";
        file << "TOTAL_HINTS_USED=" << player.totalHintsUsed << "\n";
        file << "TOTAL_COINS_EARNED=" << player.totalCoinsEarned << "\n";
        file << "LAST_REWARD_DAY=" << player.lastRewardDay << "\n";
        file << "LAST_CHALLENGE_DAY=" << player.lastChallengeDay << "\n";
        file << "NEON_EFFECTS=" << (player.animations ? "ON" : "OFF") << "\n";
        file << "ACHIEVEMENTS=" << joinText(player.achievements, '|') << "\n";
        file << "END_PLAYER\n";
        file << repeatCharacter('=', 60) << "\n\n";
    }
    file.close();
}

void loadLeaderboard() {
    leaderboard.clear();
    ifstream file(LEADERBOARD_FILE);
    if (!file.is_open()) {
        return;
    }

    string line;
    ScoreEntry entry = {};
    bool readingScore = false;

    while (getline(file, line)) {
        if (line == "BEGIN_SCORE") {
            entry = {};
            readingScore = true;
        } else if (line == "END_SCORE" && readingScore) {
            if (!entry.username.empty()) {
                leaderboard.push_back(entry);
            }
            readingScore = false;
        } else if (readingScore) {
            string key = getKey(line);
            string value = getValue(line);

            if (key == "MATCH_ID") entry.matchId = textToInteger(value, 0);
            else if (key == "USERNAME") entry.username = value;
            else if (key == "DIFFICULTY") entry.difficulty = value;
            else if (key == "MODE") entry.mode = value;
            else if (key == "SCORE") entry.score = textToInteger(value, 0);
            else if (key == "ATTEMPTS") entry.attempts = textToInteger(value, 0);
        }
    }
    file.close();
}

void sortLeaderboard() {
    for (int i = 0; i < (int)leaderboard.size() - 1; i++) {
        for (int j = 0; j < (int)leaderboard.size() - i - 1; j++) {
            bool wrongOrder = leaderboard[j].score < leaderboard[j + 1].score;
            bool sameScoreSlower = leaderboard[j].score == leaderboard[j + 1].score
                                   && leaderboard[j].attempts > leaderboard[j + 1].attempts;

            if (wrongOrder || sameScoreSlower) {
                ScoreEntry temporary = leaderboard[j];
                leaderboard[j] = leaderboard[j + 1];
                leaderboard[j + 1] = temporary;
            }
        }
    }
}

void saveLeaderboard() {
    sortLeaderboard();
    ofstream file(LEADERBOARD_FILE);
    if (!file.is_open()) {
        cout << "Could not save leaderboard data.\n";
        return;
    }

    file << "# CLOUDEXIFY NEON NUMBER ARENA - LEADERBOARD\n";
    file << "# Entries are ordered from highest to lowest score.\n";
    file << "TOTAL_SCORES=" << leaderboard.size() << "\n\n";

    for (int i = 0; i < (int)leaderboard.size(); i++) {
        ScoreEntry entry = leaderboard[i];
        file << repeatCharacter('-', 52) << "\n";
        file << "BEGIN_SCORE\n";
        file << "MATCH_ID=" << entry.matchId << "\n";
        file << "USERNAME=" << entry.username << "\n";
        file << "DIFFICULTY=" << entry.difficulty << "\n";
        file << "MODE=" << entry.mode << "\n";
        file << "SCORE=" << entry.score << "\n";
        file << "ATTEMPTS=" << entry.attempts << "\n";
        file << "END_SCORE\n";
    }
    file << repeatCharacter('-', 52) << "\n";
    file.close();
}

void loadHistory() {
    matchHistory.clear();
    ifstream file(HISTORY_FILE);
    if (!file.is_open()) {
        return;
    }

    string line;
    HistoryEntry entry = {};
    bool readingMatch = false;

    while (getline(file, line)) {
        if (line == "BEGIN_MATCH") {
            entry = {};
            readingMatch = true;
        } else if (line == "END_MATCH" && readingMatch) {
            if (!entry.username.empty()) {
                matchHistory.push_back(entry);
            }
            readingMatch = false;
        } else if (readingMatch) {
            string key = getKey(line);
            string value = getValue(line);

            if (key == "MATCH_ID") entry.matchId = textToInteger(value, 0);
            else if (key == "USERNAME") entry.username = value;
            else if (key == "DIFFICULTY") entry.difficulty = value;
            else if (key == "MODE") entry.mode = value;
            else if (key == "RESULT") entry.result = value;
            else if (key == "ATTEMPTS") entry.attempts = textToInteger(value, 0);
            else if (key == "SCORE") entry.score = textToInteger(value, 0);
            else if (key == "SECRET_NUMBER") entry.secretNumber = textToInteger(value, 0);
        }
    }
    file.close();
}

void saveHistory() {
    ofstream file(HISTORY_FILE);
    if (!file.is_open()) {
        cout << "Could not save match history.\n";
        return;
    }

    file << "# CLOUDEXIFY NEON NUMBER ARENA - MATCH HISTORY\n";
    file << "# Every completed or abandoned game has one record.\n";
    file << "TOTAL_MATCHES=" << matchHistory.size() << "\n\n";

    for (int i = 0; i < (int)matchHistory.size(); i++) {
        HistoryEntry entry = matchHistory[i];
        file << repeatCharacter('-', 52) << "\n";
        file << "BEGIN_MATCH\n";
        file << "MATCH_ID=" << entry.matchId << "\n";
        file << "USERNAME=" << entry.username << "\n";
        file << "DIFFICULTY=" << entry.difficulty << "\n";
        file << "MODE=" << entry.mode << "\n";
        file << "RESULT=" << entry.result << "\n";
        file << "ATTEMPTS=" << entry.attempts << "\n";
        file << "SCORE=" << entry.score << "\n";
        file << "SECRET_NUMBER=" << entry.secretNumber << "\n";
        file << "END_MATCH\n";
    }
    file << repeatCharacter('-', 52) << "\n";
    file.close();
}

void loadAdmin() {
    ifstream file(ADMIN_FILE);
    if (!file.is_open()) {
        return;
    }

    string line;
    while (getline(file, line)) {
        string key = getKey(line);
        string value = getValue(line);
        if (key == "USERNAME") adminUsername = value;
        else if (key == "PASSWORD") adminPassword = value;
    }
    file.close();
}

void loadAllData() {
    loadPlayers();
    loadLeaderboard();
    loadHistory();
    loadAdmin();
}

void saveAllData() {
    savePlayers();
    saveLeaderboard();
    saveHistory();
}

// --------------------------- GAME DISPLAY ---------------------------

void showSplashScreen() {
    clearScreen();
    cout << "\n";
    cout << paint("      +================================================================+", CYAN) << "\n";
    cout << paint("      |" + string(64, ' ') + "|", CYAN) << "\n";
    cout << paint("      |" + centerText("C L O U D E X I F Y   P R E S E N T S", 64) + "|", CYAN) << "\n";
    cout << paint("      |" + string(64, ' ') + "|", CYAN) << "\n";
    cout << paint("      |", CYAN) << paint(centerText("N E O N   N U M B E R   A R E N A", 64), PURPLE + BOLD) << paint("|", CYAN) << "\n";
    cout << paint("      |" + string(64, ' ') + "|", CYAN) << "\n";
    cout << paint("      |", CYAN) << paint(centerText("PLAY  //  CLIMB  //  OUTSMART  //  DOMINATE", 64), WHITE) << paint("|", CYAN) << "\n";
    cout << paint("      |" + string(64, ' ') + "|", CYAN) << "\n";
    cout << paint("      +================================================================+", CYAN) << "\n";
    cout << "\n" << paint("                 A competitive guessing experience - v2.0", GRAY) << "\n";
    pauseScreen();
}

void showHelp() {
    printHeader("ARENA FIELD MANUAL");
    printSmallHeader("CORE LOOP");
    cout << "  1. Sign in, choose a mode and select a difficulty tier.\n";
    cout << "  2. Find the secret before your attempt meter reaches zero.\n";
    cout << "  3. Enter " << paint("0", YELLOW) << " to deploy intel; enter "
         << paint("-1", RED) << " to abandon the round.\n";
    cout << "  4. Win score, XP, coins, streak bonuses and achievements.\n";
    printSmallHeader("MODE MULTIPLIERS");
    cout << "  " << paint("CLASSIC", GREEN) << "  x1.00  Direction + proximity scanner\n";
    cout << "  " << paint("RANKED ", YELLOW) << "  x1.25  Direction + arena rating changes\n";
    cout << "  " << paint("EXTREME", RED) << "  x1.75  No direction and no intel\n";
    printSmallHeader("LIVE OPS");
    cout << "  Claim one login reward and enter one shared daily challenge each UTC day.\n";
    pauseScreen();
}

void showLeaderboard(bool shouldPause) {
    sortLeaderboard();
    printHeader("GLOBAL ARENA LEADERBOARD // TOP 10");

    if (leaderboard.empty()) {
        cout << "No winning scores have been recorded yet.\n";
    } else {
        cout << paint("  LIVE RANKINGS", PURPLE + BOLD) << "\n\n";
        cout << left
             << setw(6) << "Rank"
             << setw(18) << "Player"
             << setw(12) << "Score"
             << setw(11) << "Attempts"
             << setw(12) << "Difficulty"
             << setw(12) << "Mode" << "\n";
        cout << paint(repeatCharacter('-', 71), BLUE) << "\n";

        int limit = (int)leaderboard.size();
        if (limit > 10) limit = 10;

        for (int i = 0; i < limit; i++) {
            ScoreEntry entry = leaderboard[i];
            string medal = (i == 0 ? "#1" : (i == 1 ? "#2" : (i == 2 ? "#3" : "#" + to_string(i + 1))));
            cout << left
                 << setw(6) << medal
                 << setw(18) << shortenText(entry.username, 16)
                 << setw(12) << entry.score
                 << setw(11) << entry.attempts
                 << setw(12) << entry.difficulty
                 << setw(12) << entry.mode << "\n";
        }
    }

    if (shouldPause) {
        pauseScreen();
    }
}

// --------------------------- ACCOUNT SYSTEM ---------------------------

void createAccount() {
    printHeader("CREATE NEW PLAYER ACCOUNT");

    string username;
    while (true) {
        username = readRequiredText("Choose username (3-18 letters/numbers/_): ");
        if (!isValidUsername(username)) {
            cout << "Username must be 3-18 characters and use only letters, numbers, or _.\n";
        } else if (findPlayer(username) != -1) {
            cout << "That username already exists.\n";
        } else {
            break;
        }
    }

    string password;
    while (true) {
        password = readRequiredText("Choose password (at least 4 characters): ");
        if (password.size() >= 4) {
            break;
        }
        cout << "Password is too short.\n";
    }

    string displayName = readRequiredText("Display name: ");
    Player player = createDefaultPlayer(username, password, displayName);
    players.push_back(player);
    savePlayers();

    cout << "\nAccount created successfully!\n";
    cout << "Welcome gift: 150 coins and 1 hint token.\n";
    pauseScreen();
}

bool loginPlayer() {
    printHeader("PLAYER LOGIN");
    string username = readRequiredText("Username: ");
    string password = readRequiredText("Password: ");
    int playerIndex = findPlayer(username);

    if (playerIndex == -1 || players[playerIndex].password != password) {
        cout << "\nIncorrect username or password.\n";
        pauseScreen();
        return false;
    }

    currentPlayerIndex = playerIndex;
    colorsEnabled = players[playerIndex].animations && (getenv("NO_COLOR") == 0);
    cout << "\nWelcome back, " << players[playerIndex].displayName << "!\n";
    cout << "Rank: " << players[playerIndex].rank
         << " | Level: " << players[playerIndex].level
         << " | Coins: " << players[playerIndex].coins << "\n";
    pauseScreen();
    return true;
}

// --------------------------- PLAYER PAGES ---------------------------

void showProfile() {
    Player player = players[currentPlayerIndex];
    printHeader("PLAYER IDENTITY // CAREER CARD");
    cout << "  " << paint(player.displayName, PURPLE + BOLD)
         << "  " << paint("<" + player.title + ">", GRAY) << "\n\n";
    cout << left;
    cout << setw(22) << "Username" << ": " << player.username << "\n";
    cout << setw(22) << "Display Name" << ": " << player.displayName << "\n";
    cout << setw(22) << "Title" << ": " << player.title << "\n";
    cout << setw(22) << "Rank" << ": " << player.rank << "\n";
    cout << setw(22) << "Level" << ": " << player.level << "\n";
    cout << setw(22) << "XP" << ": " << player.xp
         << " (" << player.xp % 100 << "/100 to next level)\n";
    cout << setw(22) << "Level Progress" << ": "
         << paint(progressBar(player.xp % 100, 100, 24), CYAN) << "\n";
    cout << setw(22) << "Arena Rating" << ": " << player.rating << " RP\n";
    cout << setw(22) << "Coins" << ": " << player.coins << "\n";
    cout << setw(22) << "Hint Tokens" << ": " << player.hintTokens << "\n";
    cout << setw(22) << "Achievements" << ": " << player.achievements.size() << "/12\n";
    pauseScreen();
}

void showStatistics() {
    Player player = players[currentPlayerIndex];
    int totalGames = player.wins + player.losses;
    double winRate = 0;
    if (totalGames > 0) {
        winRate = player.wins * 100.0 / totalGames;
    }

    printHeader("PERFORMANCE TELEMETRY");
    cout << left << fixed << setprecision(1);
    cout << setw(24) << "Games Played" << ": " << totalGames << "\n";
    cout << setw(24) << "Wins" << ": " << player.wins << "\n";
    cout << setw(24) << "Losses" << ": " << player.losses << "\n";
    cout << setw(24) << "Win Rate" << ": " << winRate << "%\n";
    cout << setw(24) << "Best Score" << ": " << player.bestScore << "\n";
    cout << setw(24) << "Fewest Attempts" << ": ";
    if (player.bestAttempts == 0) cout << "No win yet\n";
    else cout << player.bestAttempts << "\n";
    cout << setw(24) << "Current Win Streak" << ": " << player.currentStreak << "\n";
    cout << setw(24) << "Best Win Streak" << ": " << player.bestStreak << "\n";
    cout << setw(24) << "Total Valid Guesses" << ": " << player.totalGuesses << "\n";
    cout << setw(24) << "Intel Tokens Used" << ": " << player.totalHintsUsed << "\n";
    cout << setw(24) << "Lifetime Coins Earned" << ": " << player.totalCoinsEarned << "\n";
    pauseScreen();
}

void showPlayerHistory() {
    printHeader("MY MATCH HISTORY");
    cout << left
         << setw(8) << "Match"
         << setw(12) << "Result"
         << setw(12) << "Level"
         << setw(12) << "Mode"
         << setw(11) << "Attempts"
         << setw(10) << "Score" << "\n";
    cout << paint(repeatCharacter('-', 65), BLUE) << "\n";

    int shown = 0;
    for (int i = (int)matchHistory.size() - 1; i >= 0 && shown < 12; i--) {
        if (matchHistory[i].username == players[currentPlayerIndex].username) {
            HistoryEntry entry = matchHistory[i];
            cout << left
                 << setw(8) << entry.matchId
                 << setw(12) << entry.result
                 << setw(12) << entry.difficulty
                 << setw(12) << entry.mode
                 << setw(11) << entry.attempts
                 << setw(10) << entry.score << "\n";
            shown++;
        }
    }

    if (shown == 0) {
        cout << "No matches recorded for this player.\n";
    }
    pauseScreen();
}

void showAchievements() {
    vector<string> allAchievements;
    allAchievements.push_back("First Victory");
    allAchievements.push_back("Perfect Guess");
    allAchievements.push_back("Sharp Shooter");
    allAchievements.push_back("Hot Streak");
    allAchievements.push_back("Experienced Player");
    allAchievements.push_back("Coin Collector");
    allAchievements.push_back("Rising Star");
    allAchievements.push_back("Ten Wins Club");
    allAchievements.push_back("Century Thinker");
    allAchievements.push_back("Ranked Elite");
    allAchievements.push_back("Intel Specialist");
    allAchievements.push_back("Daily Challenger");

    printHeader("ACHIEVEMENT CABINET");
    for (int i = 0; i < (int)allAchievements.size(); i++) {
        bool unlocked = hasAchievement(currentPlayerIndex, allAchievements[i]);
        cout << "  " << paint(unlocked ? "[UNLOCKED]" : "[ LOCKED ]",
                              unlocked ? GREEN : GRAY)
             << "  " << allAchievements[i] << "\n";
    }
    cout << "\nProgress: "
         << players[currentPlayerIndex].achievements.size()
         << "/" << allAchievements.size() << " achievements\n";
    pauseScreen();
}

void openShop() {
    while (true) {
        Player player = players[currentPlayerIndex];
        printHeader("INTEL MARKET // HINT SHOP");
        cout << "  Wallet " << paint(to_string(player.coins) + " coins", YELLOW)
             << "  |  Inventory " << paint(to_string(player.hintTokens) + " intel", CYAN) << "\n\n";
        menuItem("1", "Single Scan", "1 intel token // 25 coins");
        menuItem("2", "Tactical Pack", "3 intel tokens // 60 coins");
        menuItem("0", "Return", "Back to command deck");

        int choice = readInteger("\nChoose: ", 0, 2);
        if (choice == 0) {
            return;
        }

        int price = (choice == 1) ? 25 : 60;
        int tokens = (choice == 1) ? 1 : 3;
        if (players[currentPlayerIndex].coins < price) {
            showNotice("DECLINED", "You do not have enough coins.", RED);
        } else {
            players[currentPlayerIndex].coins -= price;
            players[currentPlayerIndex].hintTokens += tokens;
            savePlayers();
            showNotice("PURCHASED", "Received " + to_string(tokens)
                       + " intel token(s).", GREEN);
        }
        pauseScreen();
    }
}

void resetOwnProgress() {
    if (!askYesNo("Reset game statistics, XP, coins, and achievements")) {
        return;
    }

    string username = players[currentPlayerIndex].username;
    string password = players[currentPlayerIndex].password;
    string displayName = players[currentPlayerIndex].displayName;
    players[currentPlayerIndex] = createDefaultPlayer(username, password, displayName);
    savePlayers();
    cout << "Your game progress was reset. Account login was kept.\n";
    pauseScreen();
}

void openSettings() {
    while (true) {
        printHeader("PLAYER SETTINGS");
        cout << "1. Change display name\n";
        cout << "2. Change password\n";
        cout << "3. Toggle neon color effects (currently "
             << (players[currentPlayerIndex].animations ? "ON" : "OFF") << ")\n";
        cout << "4. Reset my game progress\n";
        cout << "0. Return to dashboard\n";

        int choice = readInteger("\nChoose: ", 0, 4);
        if (choice == 0) return;

        if (choice == 1) {
            players[currentPlayerIndex].displayName =
                readRequiredText("New display name: ");
            savePlayers();
            cout << "Display name updated.\n";
            pauseScreen();
        } else if (choice == 2) {
            string current = readRequiredText("Current password: ");
            if (current != players[currentPlayerIndex].password) {
                cout << "Incorrect current password.\n";
            } else {
                string replacement = readRequiredText("New password: ");
                if (replacement.size() < 4) {
                    cout << "Password must contain at least 4 characters.\n";
                } else {
                    players[currentPlayerIndex].password = replacement;
                    savePlayers();
                    cout << "Password updated.\n";
                }
            }
            pauseScreen();
        } else if (choice == 3) {
            players[currentPlayerIndex].animations =
                !players[currentPlayerIndex].animations;
            colorsEnabled = players[currentPlayerIndex].animations
                            && (getenv("NO_COLOR") == 0);
            savePlayers();
            cout << "Neon effect preference updated.\n";
            pauseScreen();
        } else {
            resetOwnProgress();
        }
    }
}

// --------------------------- GAMEPLAY ---------------------------

Difficulty getDifficulty(int choice) {
    Difficulty difficulty;
    if (choice == 1) {
        difficulty.name = "Easy";
        difficulty.maximumNumber = 50;
        difficulty.maximumAttempts = 10;
        difficulty.basePoints = 100;
    } else if (choice == 2) {
        difficulty.name = "Medium";
        difficulty.maximumNumber = 100;
        difficulty.maximumAttempts = 8;
        difficulty.basePoints = 250;
    } else if (choice == 3) {
        difficulty.name = "Hard";
        difficulty.maximumNumber = 500;
        difficulty.maximumAttempts = 6;
        difficulty.basePoints = 500;
    } else {
        difficulty.name = "Extreme";
        difficulty.maximumNumber = 1000;
        difficulty.maximumAttempts = 5;
        difficulty.basePoints = 1000;
    }
    return difficulty;
}

string getModeName(int choice) {
    if (choice == 1) return "Classic";
    if (choice == 2) return "Ranked";
    return "Extreme";
}

void showProximity(int secretNumber, int guess, int maximumNumber) {
    int distance = abs(secretNumber - guess);
    double percentage = distance * 100.0 / maximumNumber;

    if (percentage <= 2) showNotice("SCANNER", "BURNING HOT // signal locked", RED);
    else if (percentage <= 5) showNotice("SCANNER", "Very hot // extremely close", RED);
    else if (percentage <= 12) showNotice("SCANNER", "Hot // closing in", YELLOW);
    else if (percentage <= 25) showNotice("SCANNER", "Warm // within range", YELLOW);
    else showNotice("SCANNER", "Cold // change your approach", BLUE);
}

void givePurchasedHint(int secretNumber, int maximumNumber, int hintNumber) {
    int hintType = (hintNumber - 1) % 4;
    if (hintType == 0) {
        showNotice("INTEL", "Parity scan: target is "
                   + string((secretNumber % 2 == 0) ? "EVEN." : "ODD."), YELLOW);
    } else if (hintType == 1) {
        int middle = maximumNumber / 2;
        if (secretNumber <= middle) {
            showNotice("INTEL", "Zone scan: LOWER half (1-"
                       + to_string(middle) + ").", YELLOW);
        } else {
            showNotice("INTEL", "Zone scan: UPPER half ("
                       + to_string(middle + 1) + "-" + to_string(maximumNumber) + ").", YELLOW);
        }
    } else if (hintType == 2) {
        string relation = (secretNumber % 3 == 0) ? "is" : "is NOT";
        showNotice("INTEL", "Factor scan: target " + relation + " divisible by 3.", YELLOW);
    } else {
        int lower = ((secretNumber - 1) / 10) * 10 + 1;
        int upper = min(lower + 9, maximumNumber);
        showNotice("INTEL", "Precision scan: target lies between "
                   + to_string(lower) + " and " + to_string(upper) + ".", YELLOW);
    }
}

int nextMatchId() {
    int largest = 0;
    for (int i = 0; i < (int)matchHistory.size(); i++) {
        if (matchHistory[i].matchId > largest) {
            largest = matchHistory[i].matchId;
        }
    }
    return largest + 1;
}

void recordMatch(string difficulty, string mode, string result,
                 int attempts, int score, int secretNumber) {
    HistoryEntry entry = {};
    entry.matchId = nextMatchId();
    entry.username = players[currentPlayerIndex].username;
    entry.difficulty = difficulty;
    entry.mode = mode;
    entry.result = result;
    entry.attempts = attempts;
    entry.score = score;
    entry.secretNumber = secretNumber;
    matchHistory.push_back(entry);

    if (result == "WIN") {
        ScoreEntry scoreEntry = {};
        scoreEntry.matchId = entry.matchId;
        scoreEntry.username = entry.username;
        scoreEntry.difficulty = difficulty;
        scoreEntry.mode = mode;
        scoreEntry.score = score;
        scoreEntry.attempts = attempts;
        leaderboard.push_back(scoreEntry);
    }
}

void playGame() {
    printHeader("QUEUE SELECT // CHOOSE MODE");
    menuItem("1", "Classic Scan", "x1.00 // direction + proximity");
    menuItem("2", "Ranked Duel", "x1.25 // rating is on the line");
    menuItem("3", "Blackout", "x1.75 // no direction, no intel");
    int modeChoice = readInteger("\nMode: ", 1, 3);
    string mode = getModeName(modeChoice);

    printHeader("ARENA TIER // CHOOSE DIFFICULTY");
    cout << "  " << paint("TIER", PURPLE + BOLD) << "       RANGE       ATTEMPTS      BASE\n";
    cout << paint(repeatCharacter('-', 54), BLUE) << "\n";
    cout << "  [1] Easy       1 - 50          10          100\n";
    cout << "  [2] Medium     1 - 100          8          250\n";
    cout << "  [3] Hard       1 - 500          6          500\n";
    cout << "  [4] Extreme    1 - 1000         5         1000\n";
    int difficultyChoice = readInteger("\nDifficulty: ", 1, 4);
    Difficulty difficulty = getDifficulty(difficultyChoice);

    int secretNumber = (rand() % difficulty.maximumNumber) + 1;
    int attempts = 0;
    int hintsUsed = 0;
    bool won = false;
    bool quit = false;

    printHeader(mode + " // " + difficulty.name + " ARENA");
    cout << "  Target range  : " << paint("1 - " + to_string(difficulty.maximumNumber), CYAN) << "\n";
    cout << "  Attempt budget: " << paint(to_string(difficulty.maximumAttempts), YELLOW) << "\n";
    if (modeChoice != 3) {
        cout << "Enter 0 to spend a hint token.";
    }
    cout << " Enter -1 to leave this round.\n";

    while (attempts < difficulty.maximumAttempts && !won && !quit) {
        int remaining = difficulty.maximumAttempts - attempts;
        cout << "\n  Attempts " << paint(progressBar(remaining, difficulty.maximumAttempts, 18),
                                             remaining <= 2 ? RED : GREEN)
             << " " << remaining << "/" << difficulty.maximumAttempts << "\n";
        string input = readText("Your guess: ");
        stringstream converter(input);
        int guess;
        char extra;

        if (!(converter >> guess) || (converter >> extra)) {
            cout << "Invalid input. Enter one whole number.\n";
            continue;
        }

        if (guess == -1) {
            quit = true;
            continue;
        }

        if (guess == 0) {
            if (modeChoice == 3) {
                cout << "Hints are disabled in Extreme mode.\n";
            } else if (players[currentPlayerIndex].hintTokens <= 0) {
                cout << "No hint tokens. Buy tokens from the shop.\n";
            } else {
                players[currentPlayerIndex].hintTokens--;
                hintsUsed++;
                players[currentPlayerIndex].totalHintsUsed++;
                givePurchasedHint(secretNumber, difficulty.maximumNumber, hintsUsed);
                savePlayers();
            }
            continue;
        }

        if (guess < 1 || guess > difficulty.maximumNumber) {
            showNotice("INVALID", "Guess must be from 1 to "
                       + to_string(difficulty.maximumNumber) + ". Attempt preserved.", RED);
            continue;
        }

        attempts++;
        players[currentPlayerIndex].totalGuesses++;

        if (guess == secretNumber) {
            won = true;
            continue;
        }

        if (modeChoice == 3) {
            showNotice("MISS", "Blackout mode reveals no direction.", RED);
        } else {
            if (guess < secretNumber) showNotice("LOW", "Move higher.", BLUE);
            else showNotice("HIGH", "Move lower.", PURPLE);

            if (modeChoice == 1) {
                showProximity(secretNumber, guess, difficulty.maximumNumber);
            }
        }
    }

    int score = 0;
    if (won) {
        int attemptsRemaining = difficulty.maximumAttempts - attempts;
        double multiplier = (modeChoice == 2) ? 1.25 : ((modeChoice == 3) ? 1.75 : 1.0);
        int rawScore = difficulty.basePoints + attemptsRemaining * 25
                       + players[currentPlayerIndex].currentStreak * 15
                       - hintsUsed * 20;
        score = (int)(rawScore * multiplier);
        if (score < 10) score = 10;
        int coinsWon = difficulty.basePoints / 10 + attemptsRemaining * 4;
        int xpWon = 30 + difficulty.basePoints / 10;

        players[currentPlayerIndex].wins++;
        players[currentPlayerIndex].currentStreak++;
        if (players[currentPlayerIndex].currentStreak
            > players[currentPlayerIndex].bestStreak) {
            players[currentPlayerIndex].bestStreak =
                players[currentPlayerIndex].currentStreak;
        }
        if (score > players[currentPlayerIndex].bestScore) {
            players[currentPlayerIndex].bestScore = score;
        }
        if (players[currentPlayerIndex].bestAttempts == 0
            || attempts < players[currentPlayerIndex].bestAttempts) {
            players[currentPlayerIndex].bestAttempts = attempts;
        }
        players[currentPlayerIndex].coins += coinsWon;
        players[currentPlayerIndex].totalCoinsEarned += coinsWon;
        players[currentPlayerIndex].xp += xpWon;
        if (modeChoice == 2) players[currentPlayerIndex].rating += 25 + attemptsRemaining * 2;
        updateRankAndTitle(currentPlayerIndex);

        cout << "\n" << paint(repeatCharacter('=', 62), GREEN) << "\n";
        cout << "  " << paint("TARGET ACQUIRED", GREEN + BOLD)
             << " // secret " << secretNumber << "\n";
        cout << "  Attempts: " << attempts
             << " | Score: " << score
             << " | Coins earned: " << coinsWon
             << " | XP earned: " << xpWon << "\n";
        if (modeChoice == 2) cout << "  Ranked rating: +" << 25 + attemptsRemaining * 2 << " RP\n";
        cout << paint(repeatCharacter('=', 62), GREEN) << "\n";

        recordMatch(difficulty.name, mode, "WIN",
                    attempts, score, secretNumber);
        checkAchievements(currentPlayerIndex, attempts, true);
    } else {
        players[currentPlayerIndex].losses++;
        players[currentPlayerIndex].currentStreak = 0;
        players[currentPlayerIndex].xp += 5;
        if (modeChoice == 2) players[currentPlayerIndex].rating =
            max(0, players[currentPlayerIndex].rating - 15);
        updateRankAndTitle(currentPlayerIndex);

        string result = quit ? "QUIT" : "LOSS";
        showNotice(quit ? "ABANDONED" : "DEFEAT", "Target was "
                   + to_string(secretNumber) + (modeChoice == 2 ? " // -15 RP" : ""), RED);
        recordMatch(difficulty.name, mode, result,
                    attempts, 0, secretNumber);
        checkAchievements(currentPlayerIndex, attempts, false);
    }

    saveAllData();
    pauseScreen();
}

int currentUtcDay() {
    return (int)(time(0) / 86400);
}

void claimDailyReward() {
    printHeader("LIVE OPS // DAILY LOGIN CACHE");
    int today = currentUtcDay();
    Player &player = players[currentPlayerIndex];

    if (player.lastRewardDay == today) {
        showNotice("CLAIMED", "Today's cache is already in your inventory.", YELLOW);
        cout << "\n  Next cache unlocks after the UTC day changes.\n";
        pauseScreen();
        return;
    }

    int coins = min(100, 45 + player.level * 5);
    int intel = (player.currentStreak >= 2) ? 2 : 1;
    player.coins += coins;
    player.totalCoinsEarned += coins;
    player.hintTokens += intel;
    player.lastRewardDay = today;
    savePlayers();

    cout << "\n  +------------------------------------------------------+\n";
    cout << "  |  " << paint("DAILY CACHE OPENED", GREEN + BOLD)
         << string(29, ' ') << "|\n";
    cout << "  |  Coins       +" << setw(4) << left << coins << string(33, ' ') << "|\n";
    cout << "  |  Intel       +" << setw(4) << left << intel << string(33, ' ') << "|\n";
    cout << "  +------------------------------------------------------+\n";
    pauseScreen();
}

void playDailyChallenge() {
    printHeader("LIVE OPS // DAILY SHARED TARGET");
    int today = currentUtcDay();
    Player &player = players[currentPlayerIndex];

    if (player.lastChallengeDay == today) {
        showNotice("LOCKED", "Today's challenge entry has already been used.", YELLOW);
        cout << "\n  One attempt is issued to every player per UTC day.\n";
        pauseScreen();
        return;
    }

    const int maximumNumber = 100;
    const int maximumAttempts = 7;
    int secretNumber = (int)(((long long)today * 73 + 41) % maximumNumber) + 1;
    int attempts = 0;
    bool won = false;
    bool quit = false;
    player.lastChallengeDay = today;
    savePlayers();

    cout << "  Every player receives the same target today.\n";
    cout << "  Range: " << paint("1 - 100", CYAN)
         << "  |  Attempts: " << paint("7", YELLOW)
         << "  |  Hints: " << paint("disabled", RED) << "\n";

    while (attempts < maximumAttempts && !won && !quit) {
        int remaining = maximumAttempts - attempts;
        cout << "\n  Attempts " << paint(progressBar(remaining, maximumAttempts, 18),
                                             remaining <= 2 ? RED : GREEN)
             << " " << remaining << "/" << maximumAttempts << "\n";
        string input = readText("Your guess (-1 to leave): ");
        stringstream converter(input);
        int guess;
        char extra;

        if (!(converter >> guess) || (converter >> extra)) {
            showNotice("INVALID", "Enter one whole number.", RED);
            continue;
        }
        if (guess == -1) {
            quit = true;
            continue;
        }
        if (guess < 1 || guess > maximumNumber) {
            showNotice("INVALID", "Target range is 1 to 100. Attempt preserved.", RED);
            continue;
        }

        attempts++;
        player.totalGuesses++;
        if (guess == secretNumber) {
            won = true;
        } else if (guess < secretNumber) {
            showNotice("LOW", "Move higher.", BLUE);
            showProximity(secretNumber, guess, maximumNumber);
        } else {
            showNotice("HIGH", "Move lower.", PURPLE);
            showProximity(secretNumber, guess, maximumNumber);
        }
    }

    if (won) {
        int remaining = maximumAttempts - attempts;
        int score = 500 + remaining * 60;
        int coins = 120 + remaining * 5;
        player.wins++;
        player.currentStreak++;
        player.bestStreak = max(player.bestStreak, player.currentStreak);
        player.bestScore = max(player.bestScore, score);
        if (player.bestAttempts == 0 || attempts < player.bestAttempts) player.bestAttempts = attempts;
        player.coins += coins;
        player.totalCoinsEarned += coins;
        player.xp += 140;
        updateRankAndTitle(currentPlayerIndex);
        recordMatch("Daily", "Challenge", "WIN", attempts, score, secretNumber);
        checkAchievements(currentPlayerIndex, attempts, true);
        showNotice("DAILY CLEARED", "Score " + to_string(score) + " // +"
                   + to_string(coins) + " coins // +140 XP", GREEN);
    } else {
        player.losses++;
        player.currentStreak = 0;
        player.xp += 10;
        updateRankAndTitle(currentPlayerIndex);
        recordMatch("Daily", "Challenge", quit ? "QUIT" : "LOSS",
                    attempts, 0, secretNumber);
        checkAchievements(currentPlayerIndex, attempts, false);
        showNotice("DAILY FAILED", "Target was " + to_string(secretNumber)
                   + ". New challenge unlocks tomorrow.", RED);
    }

    saveAllData();
    pauseScreen();
}

void showCareerInsights() {
    Player player = players[currentPlayerIndex];
    int total = player.wins + player.losses;
    double winRate = total == 0 ? 0 : player.wins * 100.0 / total;
    int rankedGames = 0;
    int rankedWins = 0;

    for (int i = 0; i < (int)matchHistory.size(); i++) {
        HistoryEntry entry = matchHistory[i];
        if (entry.username == player.username && entry.mode == "Ranked") {
            rankedGames++;
            if (entry.result == "WIN") rankedWins++;
        }
    }

    string recommendation = "Start in Easy Classic and learn the scanner.";
    if (total >= 5 && winRate >= 75) recommendation = "Advance one difficulty tier or enter Ranked Duel.";
    else if (total >= 5 && winRate >= 50) recommendation = "Stay on your tier and reduce average attempts.";
    else if (total >= 5) recommendation = "Use Classic Scan and narrow the range systematically.";

    printHeader("CAREER INTELLIGENCE // COACH REPORT");
    cout << left << fixed << setprecision(1);
    cout << setw(24) << "Overall Win Rate" << ": " << winRate << "%\n";
    cout << setw(24) << "Ranked Record" << ": " << rankedWins << "-"
         << rankedGames - rankedWins << "\n";
    cout << setw(24) << "Arena Rating" << ": " << player.rating << " RP\n";
    cout << setw(24) << "Current Momentum" << ": " << player.currentStreak << " win streak\n";
    cout << setw(24) << "Next Level" << ": "
         << paint(progressBar(player.xp % 100, 100, 26), CYAN)
         << " " << player.xp % 100 << "/100 XP\n";
    printSmallHeader("COACH RECOMMENDATION");
    cout << "  " << paint(recommendation, YELLOW) << "\n";
    pauseScreen();
}

// --------------------------- ADMIN PANEL ---------------------------

void adminViewPlayers() {
    printHeader("ADMIN - ALL PLAYERS");
    if (players.empty()) {
        cout << "No player accounts exist.\n";
        pauseScreen();
        return;
    }

    cout << left
         << setw(18) << "Username"
         << setw(22) << "Display Name"
         << setw(11) << "Level"
         << setw(13) << "Rank"
         << setw(9) << "Coins"
         << setw(7) << "Wins" << "\n";
    cout << repeatCharacter('-', 78) << "\n";

    for (int i = 0; i < (int)players.size(); i++) {
        cout << left
             << setw(18) << shortenText(players[i].username, 16)
             << setw(22) << shortenText(players[i].displayName, 20)
             << setw(11) << players[i].level
             << setw(13) << players[i].rank
             << setw(9) << players[i].coins
             << setw(7) << players[i].wins << "\n";
    }
    pauseScreen();
}

void adminSearchPlayer() {
    printHeader("ADMIN - SEARCH PLAYER");
    string username = readRequiredText("Username: ");
    int playerIndex = findPlayer(username);
    if (playerIndex == -1) {
        cout << "Player not found.\n";
        pauseScreen();
        return;
    }

    Player player = players[playerIndex];
    cout << "\nUsername      : " << player.username << "\n";
    cout << "Display Name  : " << player.displayName << "\n";
    cout << "Rank / Level  : " << player.rank << " / " << player.level << "\n";
    cout << "XP / Coins    : " << player.xp << " / " << player.coins << "\n";
    cout << "Wins / Losses : " << player.wins << " / " << player.losses << "\n";
    cout << "Best Score    : " << player.bestScore << "\n";
    cout << "Achievements  : " << player.achievements.size() << "/12\n";
    pauseScreen();
}

void adminDeletePlayer() {
    printHeader("ADMIN - DELETE PLAYER");
    string username = readRequiredText("Username to delete: ");
    int playerIndex = findPlayer(username);
    if (playerIndex == -1) {
        cout << "Player not found.\n";
        pauseScreen();
        return;
    }

    if (!askYesNo("Permanently delete " + players[playerIndex].username
                  + " and related scores/history")) {
        cout << "Deletion cancelled.\n";
        pauseScreen();
        return;
    }

    string deletedUsername = players[playerIndex].username;
    for (int i = playerIndex; i < (int)players.size() - 1; i++) {
        players[i] = players[i + 1];
    }
    players.pop_back();

    vector<ScoreEntry> remainingScores;
    for (int i = 0; i < (int)leaderboard.size(); i++) {
        if (leaderboard[i].username != deletedUsername) {
            remainingScores.push_back(leaderboard[i]);
        }
    }
    leaderboard = remainingScores;

    vector<HistoryEntry> remainingHistory;
    for (int i = 0; i < (int)matchHistory.size(); i++) {
        if (matchHistory[i].username != deletedUsername) {
            remainingHistory.push_back(matchHistory[i]);
        }
    }
    matchHistory = remainingHistory;

    saveAllData();
    cout << "Player and related records deleted.\n";
    pauseScreen();
}

void adminResetCoins() {
    printHeader("ADMIN - RESET ALL COINS");
    if (!askYesNo("Set every player's coin balance to 150")) {
        return;
    }
    for (int i = 0; i < (int)players.size(); i++) {
        players[i].coins = 150;
    }
    savePlayers();
    cout << "All coin balances were reset to 150.\n";
    pauseScreen();
}

void adminResetLeaderboard() {
    printHeader("ADMIN - RESET LEADERBOARD");
    if (!askYesNo("Delete every leaderboard score")) {
        return;
    }
    leaderboard.clear();
    saveLeaderboard();
    cout << "Leaderboard cleared. Match history was preserved.\n";
    pauseScreen();
}

void adminGlobalStatistics() {
    int totalWins = 0;
    int totalLosses = 0;
    int totalCoins = 0;
    int highestScore = 0;
    string topPlayer = "None";

    for (int i = 0; i < (int)players.size(); i++) {
        totalWins += players[i].wins;
        totalLosses += players[i].losses;
        totalCoins += players[i].coins;
        if (players[i].bestScore > highestScore) {
            highestScore = players[i].bestScore;
            topPlayer = players[i].username;
        }
    }

    printHeader("ADMIN - GLOBAL STATISTICS");
    cout << left;
    cout << setw(24) << "Registered Players" << ": " << players.size() << "\n";
    cout << setw(24) << "Recorded Matches" << ": " << matchHistory.size() << "\n";
    cout << setw(24) << "Total Wins" << ": " << totalWins << "\n";
    cout << setw(24) << "Total Losses / Quits" << ": " << totalLosses << "\n";
    cout << setw(24) << "Coins in Economy" << ": " << totalCoins << "\n";
    cout << setw(24) << "Highest Personal Score" << ": " << highestScore << "\n";
    cout << setw(24) << "Top Player" << ": " << topPlayer << "\n";
    pauseScreen();
}

void openAdminPanel() {
    printHeader("ADMIN LOGIN");
    string username = readRequiredText("Admin username: ");
    string password = readRequiredText("Admin password: ");

    if (username != adminUsername || password != adminPassword) {
        cout << "Incorrect admin credentials.\n";
        pauseScreen();
        return;
    }

    while (true) {
        printHeader("ADMIN CONTROL PANEL");
        menuItem("1", "Player Registry", "View all accounts");
        menuItem("2", "Profile Search", "Find one player");
        menuItem("3", "Delete Account", "Remove player and related records");
        menuItem("4", "Economy Reset", "Set all balances to 150");
        menuItem("5", "Leaderboard Reset", "Clear competitive scores");
        menuItem("6", "Global Telemetry", "Platform-wide statistics");
        menuItem("0", "Admin Logout", "Return to main menu");

        int choice = readInteger("\nChoose: ", 0, 6);
        if (choice == 0) return;
        if (choice == 1) adminViewPlayers();
        else if (choice == 2) adminSearchPlayer();
        else if (choice == 3) adminDeletePlayer();
        else if (choice == 4) adminResetCoins();
        else if (choice == 5) adminResetLeaderboard();
        else adminGlobalStatistics();
    }
}

// --------------------------- MENUS ---------------------------

void openPlayerDashboard() {
    while (currentPlayerIndex >= 0) {
        Player player = players[currentPlayerIndex];
        printHeader("PLAYER COMMAND DECK");
        cout << "  " << paint("WELCOME BACK, " + player.displayName, WHITE + BOLD)
             << "  " << paint("// " + player.title, PURPLE) << "\n";
        cout << "  " << paint(player.rank + " LVL " + to_string(player.level), YELLOW)
             << "  |  " << player.rating << " RP"
             << "  |  " << player.coins << " coins"
             << "  |  " << player.hintTokens << " intel\n";
        cout << "  XP " << paint(progressBar(player.xp % 100, 100, 32), CYAN)
             << " " << player.xp % 100 << "/100\n\n";
        menuItem("1", "Enter Arena", "Classic // Ranked // Blackout");
        menuItem("2", "Daily Shared Target", "One competitive challenge per UTC day");
        menuItem("3", "Claim Daily Cache", "Coins + intel login reward");
        menuItem("4", "Career Intelligence", "Personal coach and performance insight");
        menuItem("5", "Identity Card", "Profile and progression");
        menuItem("6", "Performance Telemetry", "Lifetime statistics");
        menuItem("7", "Match Archive", "Latest 12 battles");
        menuItem("8", "Global Leaderboard", "Top 10 arena scores");
        menuItem("9", "Intel Market", "Buy hint tokens");
        menuItem("10", "Achievement Cabinet", "12 unlockable awards");
        menuItem("11", "Settings", "Account and reset controls");
        menuItem("0", "Logout", "Return to main menu");

        int choice = readInteger("\nChoose: ", 0, 11);
        if (choice == 0) {
            currentPlayerIndex = -1;
            showNotice("LOGOUT", "Session closed successfully.", GREEN);
            pauseScreen();
            colorsEnabled = (getenv("NO_COLOR") == 0);
        } else if (choice == 1) playGame();
        else if (choice == 2) playDailyChallenge();
        else if (choice == 3) claimDailyReward();
        else if (choice == 4) showCareerInsights();
        else if (choice == 5) showProfile();
        else if (choice == 6) showStatistics();
        else if (choice == 7) showPlayerHistory();
        else if (choice == 8) showLeaderboard(true);
        else if (choice == 9) openShop();
        else if (choice == 10) showAchievements();
        else openSettings();
    }
}

int main() {
    initializeTerminal();
    srand((unsigned int)time(0));
    loadAllData();
    showSplashScreen();

    while (true) {
        printHeader("GATEWAY // MAIN MENU");
        cout << "  " << paint("Competitive number strategy. Persistent progression. Daily live ops.", GRAY) << "\n\n";
        menuItem("1", "Player Login", "Continue your arena career");
        menuItem("2", "Create Account", "Start with 150 coins + 1 intel");
        menuItem("3", "Global Leaderboard", "View top arena scores");
        menuItem("4", "Admin Console", "Authorized access only");
        menuItem("5", "Field Manual", "Rules, modes and rewards");
        menuItem("0", "Exit", "Save all data and close");

        int choice = readInteger("\nChoose: ", 0, 5);

        if (choice == 0) {
            saveAllData();
            clearScreen();
            cout << "\n  " << paint("ARENA SESSION SAVED", GREEN + BOLD)
                 << " // See you on the leaderboard.\n\n";
            break;
        } else if (choice == 1) {
            if (loginPlayer()) {
                openPlayerDashboard();
            }
        } else if (choice == 2) {
            createAccount();
        } else if (choice == 3) {
            showLeaderboard(true);
        } else if (choice == 4) {
            openAdminPanel();
        } else {
            showHelp();
        }
    }

    return 0;
}
