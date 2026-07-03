#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <algorithm>
using namespace std;

// ==========================================
// GLOBALS
// ==========================================
const int N = 8;
char board[N][N];
bool mark[N][N];

int score = 0;
int movesLeft = 20;
int TARGET_SCORE = 500;

int INITIAL_MOVES = 20;
int INITIAL_TARGET = 500;

const char normalCandies[5] = { '@', '#', '$', '%', '&' };

// NEW SPECIAL CANDIES
bool special4Spawn = false;
int special4R = -1, special4C = -1;
char special4Candy = '0';

bool special5Spawn = false;
int special5R = -1, special5C = -1;
char special5Candy = '0';

// Game State Management
enum GameState {
    MAIN_MENU,
    DIFFICULTY_SELECT,
    HOW_TO_PLAY,
    PLAYING,
    GAME_OVER,
    GAME_WON
};

GameState currentState = MAIN_MENU;
int menuSelection = 0;
int difficultySelection = 1;

// ==========================================
// UTILITY FUNCTIONS
// ==========================================

char randomCandy() {
    return normalCandies[rand() % 5];
}

bool isNormalCandy(char ch) {
    for (int i = 0; i < 5; ++i)
        if (ch == normalCandies[i]) return true;
    return false;
}

// NEW: Special candy checkers
bool isSpecial4(char ch) {
    return (ch >= 'F' && ch <= 'J');
}

bool isSpecial5(char ch) {
    return (ch >= 'K' && ch <= 'O');
}

// NEW: Special4 converters
char toSpecial4Char(char normal) {
    switch (normal) {
    case '@': return 'F';
    case '#': return 'G';
    case '$': return 'H';
    case '%': return 'I';
    case '&': return 'J';
    default: return normal;
    }
}

char special4ToNormal(char s4) {
    switch (s4) {
    case 'F': return '@';
    case 'G': return '#';
    case 'H': return '$';
    case 'I': return '%';
    case 'J': return '&';
    default: return s4;
    }
}

// NEW: Special5 converters
char toSpecial5Char(char normal) {
    switch (normal) {
    case '@': return 'K';
    case '#': return 'L';
    case '$': return 'M';
    case '%': return 'N';
    case '&': return 'O';
    default: return normal;
    }
}

char special5ToNormal(char s5) {
    switch (s5) {
    case 'K': return '@';
    case 'L': return '#';
    case 'M': return '$';
    case 'N': return '%';
    case 'O': return '&';
    default: return s5;
    }
}

char baseColor(char ch) {
    // stripped/wrapped/color-bomb logic removed
    if (isSpecial4(ch)) return special4ToNormal(ch);
    if (isSpecial5(ch)) return special5ToNormal(ch);
    return ch;
}

bool isValidPosition(int r, int c) {
    return (r >= 0 && r < N && c >= 0 && c < N);
}

bool isAdjacent(int r1, int c1, int r2, int c2) {
    if (!isValidPosition(r1, c1) || !isValidPosition(r2, c2))
        return false;
    if (((r1 == r2) && ((c1 + 1 == c2) || (c1 - 1 == c2))) ||
        ((c1 == c2) && ((r1 + 1 == r2) || (r1 - 1 == r2))))
        return true;
    return false;
}

// New helper: compute points from marked matches based on board state before removal.
// - horizontal and vertical runs are inspected
// - runs of length 3 => +10; length 4 => +20; length >=5 => +30
int calculatePointsFromMarks(const char boardBefore[][N], bool markArr[][N]) {
    int count3 = 0, count4 = 0, count5 = 0;

    // horizontal runs
    for (int r = 0; r < N; ++r) {
        int c = 0;
        while (c < N) {
            char ch = baseColor(boardBefore[r][c]);
            if (ch == '0') { ++c; continue; }

            int runLen = 1;
            while (c + runLen < N && baseColor(boardBefore[r][c + runLen]) == ch) runLen++;

            if (runLen >= 3) {
                // check if entire run is marked
                bool allMarked = true;
                for (int k = 0; k < runLen; ++k) {
                    if (!markArr[r][c + k]) { allMarked = false; break; }
                }
                if (allMarked) {
                    if (runLen == 3) ++count3;
                    else if (runLen == 4) ++count4;
                    else ++count5; // runLen >= 5
                }
            }
            c += runLen;
        }
    }

    // vertical runs
    for (int c = 0; c < N; ++c) {
        int r = 0;
        while (r < N) {
            char ch = baseColor(boardBefore[r][c]);
            if (ch == '0') { ++r; continue; }

            int runLen = 1;
            while (r + runLen < N && baseColor(boardBefore[r + runLen][c]) == ch) runLen++;

            if (runLen >= 3) {
                bool allMarked = true;
                for (int k = 0; k < runLen; ++k) {
                    if (!markArr[r + k][c]) { allMarked = false; break; }
                }
                if (allMarked) {
                    if (runLen == 3) ++count3;
                    else if (runLen == 4) ++count4;
                    else ++count5;
                }
            }
            r += runLen;
        }
    }

    int points = count3 * 10 + count4 * 20 + count5 * 30;
    return points;
}

// ==========================================
// GAME LOGIC FUNCTIONS
// ==========================================

bool findMatches(char board[][N], bool mark[][N]) {
    bool foundMatch = false;
    special4Spawn = false;
    special5Spawn = false;

    for (int r = 0; r < N; ++r)
        for (int c = 0; c < N; ++c)
            mark[r][c] = false;

    // Priority 1: Detect 6-match for Special5
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c <= N - 6; ++c) {
            char a = baseColor(board[r][c]);
            if (a == '0') continue;

            int length = 1;
            while (c + length < N && baseColor(board[r][c + length]) == a) {
                length++;
            }

            if (length == 6 && !special5Spawn) {
                special5Spawn = true;
                special5R = r;
                special5C = c + 2;
                special5Candy = board[r][c];
                for (int i = 0; i < length; ++i) {
                    mark[r][c + i] = true;
                }
                foundMatch = true;
                goto endDetection;
            }
        }
    }

    for (int c = 0; c < N; ++c) {
        for (int r = 0; r <= N - 6; ++r) {
            char a = baseColor(board[r][c]);
            if (a == '0') continue;

            int length = 1;
            while (r + length < N && baseColor(board[r + length][c]) == a) {
                length++;
            }

            if (length == 6 && !special5Spawn) {
                special5Spawn = true;
                special5R = r + 2;
                special5C = c;
                special5Candy = board[r][c];
                for (int i = 0; i < length; ++i) {
                    mark[r + i][c] = true;
                }
                foundMatch = true;
                goto endDetection;
            }
        }
    }

    // Priority 2: Detect 5-match for Special5
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c <= N - 5; ++c) {
            char a = baseColor(board[r][c]);
            if (a == '0') continue;

            int length = 1;
            while (c + length < N && baseColor(board[r][c + length]) == a) {
                length++;
            }

            if (length == 5) {
                special5Spawn = true;
                special5R = r;
                special5C = c + 2;
                special5Candy = board[r][c];
                for (int i = 0; i < length; ++i) {
                    mark[r][c + i] = true;
                }
                foundMatch = true;
                goto endDetection;
            }
        }
    }

    for (int c = 0; c < N; ++c) {
        for (int r = 0; r <= N - 5; ++r) {
            char a = baseColor(board[r][c]);
            if (a == '0') continue;

            int length = 1;
            while (r + length < N && baseColor(board[r + length][c]) == a) {
                length++;
            }

            if (length == 5) {
                special5Spawn = true;
                special5R = r + 2;
                special5C = c;
                special5Candy = board[r][c];
                for (int i = 0; i < length; ++i) {
                    mark[r + i][c] = true;
                }
                foundMatch = true;
                goto endDetection;
            }
        }
    }

    // Priority 3: Detect 4-match for Special4
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c <= N - 4; ++c) {
            char a = baseColor(board[r][c]);
            if (a == '0') continue;

            int length = 1;
            while (c + length < N && baseColor(board[r][c + length]) == a) {
                length++;
            }

            if (length == 4) {
                special4Spawn = true;
                special4R = r;
                special4C = c + 1;
                special4Candy = board[r][c];
                for (int i = 0; i < length; ++i) {
                    mark[r][c + i] = true;
                }
                foundMatch = true;
                goto endDetection;
            }
        }
    }

    for (int c = 0; c < N; ++c) {
        for (int r = 0; r <= N - 4; ++r) {
            char a = baseColor(board[r][c]);
            if (a == '0') continue;

            int length = 1;
            while (r + length < N && baseColor(board[r + length][c]) == a) {
                length++;
            }

            if (length == 4) {
                special4Spawn = true;
                special4R = r + 1;
                special4C = c;
                special4Candy = board[r][c];
                for (int i = 0; i < length; ++i) {
                    mark[r + i][c] = true;
                }
                foundMatch = true;
                goto endDetection;
            }
        }
    }

    // Priority 4: Detect 3-match (normal)
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c <= N - 3; ++c) {
            char a = baseColor(board[r][c]);
            char b = baseColor(board[r][c + 1]);
            char d = baseColor(board[r][c + 2]);
            if (a != '0' && a == b && b == d) {
                mark[r][c] = mark[r][c + 1] = mark[r][c + 2] = true;
                foundMatch = true;
            }
        }
    }

    for (int c = 0; c < N; ++c) {
        for (int r = 0; r <= N - 3; ++r) {
            char a = baseColor(board[r][c]);
            char b = baseColor(board[r + 1][c]);
            char d = baseColor(board[r + 2][c]);

            if (a != '0' && a == b && b == d) {
                mark[r][c] = mark[r + 1][c] = mark[r + 2][c] = true;
                foundMatch = true;
            }
        }
    }

endDetection:
    // Activate special candies when matched
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            if (mark[r][c]) {
                if (isSpecial4(board[r][c])) {
                    for (int rr = r - 1; rr <= r + 1; ++rr)
                        for (int cc = c - 1; cc <= c + 1; ++cc)
                            if (rr >= 0 && rr < N && cc >= 0 && cc < N)
                                mark[rr][cc] = true;
                    foundMatch = true;
                }
                if (isSpecial5(board[r][c])) {
                    for (int col = 0; col < N; ++col)
                        mark[r][col] = true;
                    for (int row = 0; row < N; ++row)
                        mark[row][c] = true;
                    foundMatch = true;
                }
            }
        }
    }
    return foundMatch;
}

int removeMatches(char board[][N], bool mark[][N]) {
    int removedCount = 0;
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            if (mark[r][c]) {
                board[r][c] = '0';
                removedCount++;
            }
        }
    }

    // Priority: Special5 > Special4
    if (special5Spawn) {
        if (special4Spawn) special4Spawn = false;
    }
    else if (special4Spawn) {
        // nothing else to deactivate in this simplified build
    }

    if (special5Spawn) {
        char base = baseColor(special5Candy);
        char special5 = toSpecial5Char(base);
        board[special5R][special5C] = special5;
        special5Spawn = false;
        cout << "=== SPECIAL5 (Row+Col Explosion) created at (" << special5R << "," << special5C << ") ===" << endl;
    }

    if (special4Spawn) {
        char base = baseColor(special4Candy);
        char special4 = toSpecial4Char(base);
        board[special4R][special4C] = special4;
        special4Spawn = false;
        cout << "=== SPECIAL4 (3x3 Explosion) created at (" << special4R << "," << special4C << ") ===" << endl;
    }

    return removedCount;
}

void applyGravity(char board[][N]) {
    for (int c = 0; c < N; ++c) {
        int writeRow = N - 1;
        for (int r = N - 1; r >= 0; --r) {
            if (board[r][c] != '0') {
                if (writeRow != r) {
                    board[writeRow][c] = board[r][c];
                }
                writeRow--;
            }
        }
        while (writeRow >= 0) {
            board[writeRow][c] = randomCandy();
            writeRow--;
        }
    }
}

int ChainReaction(char board[][N], bool mark[][N], int& score) {
    int totalRemoved = 0;
    bool chainOccurred = true;
    int chainNumber = 1;

    while (chainOccurred) {
        chainOccurred = false;
        if (findMatches(board, mark)) {
            chainOccurred = true;

            // compute points from matches BEFORE removing
            char boardCopy[N][N];
            for (int r = 0; r < N; ++r)
                for (int c = 0; c < N; ++c)
                    boardCopy[r][c] = board[r][c];

            int points = calculatePointsFromMarks(boardCopy, mark);

            int removed = removeMatches(board, mark);
            totalRemoved += removed;

            // award points (3-match +10, 4-match +20, 5+ matches +30)
            score += points;

            applyGravity(board);
            chainNumber++;
        }
    }

    return totalRemoved;
}

void initGame() {
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            board[r][c] = randomCandy();
        }
    }

    bool initial = true;
    while (initial) {
        initial = false;
        bool tempMark[N][N];
        for (int r = 0; r < N; r++) for (int c = 0; c < N; c++) tempMark[r][c] = false;

        if (findMatches(board, tempMark)) {
            for (int r = 0; r < N; ++r) {
                for (int c = 0; c < N; ++c) {
                    if (tempMark[r][c]) {
                        board[r][c] = randomCandy();
                        initial = true;
                    }
                }
            }
        }
    }

    score = 0;
    movesLeft = INITIAL_MOVES;
}

void setDifficulty(int difficulty) {
    if (difficulty == 0) {
        INITIAL_MOVES = 15;
        TARGET_SCORE = 400;
    }
    else if (difficulty == 1) {
        INITIAL_MOVES = 12;
        TARGET_SCORE = 500;
    }
    else if (difficulty == 2) {
        INITIAL_MOVES = 10;
        TARGET_SCORE = 600;
    }
}

bool attemptMove(int r1, int c1, int r2, int c2) {
    if (!isAdjacent(r1, c1, r2, c2)) return false;

    bool special4Activated = false;
    bool special5Activated = false;
    int actR = -1, actC = -1;

    char candy1 = board[r1][c1];
    char candy2 = board[r2][c2];

    std::swap(board[r1][c1], board[r2][c2]);

    if (isSpecial4(candy1) && baseColor(candy2) != '0' && !isSpecial4(candy2)) {
        special4Activated = true; actR = r2; actC = c2;
    }
    else if (isSpecial4(candy2) && baseColor(candy1) != '0' && !isSpecial4(candy1)) {
        special4Activated = true; actR = r1; actC = c1;
    }

    if (isSpecial5(candy1) && baseColor(candy2) != '0' && !isSpecial5(candy2)) {
        special5Activated = true; actR = r2; actC = c2;
    }
    else if (isSpecial5(candy2) && baseColor(candy1) != '0' && !isSpecial5(candy1)) {
        special5Activated = true; actR = r1; actC = c1;
    }

    // Handle special4 activation on swap (explodes 3x3 centered where it lands)
    if (special4Activated) {
        for (int r = 0; r < N; ++r) for (int c = 0; c < N; ++c) mark[r][c] = false;

        for (int rr = actR - 1; rr <= actR + 1; ++rr) {
            for (int cc = actC - 1; cc <= actC + 1; ++cc) {
                if (rr >= 0 && rr < N && cc >= 0 && cc < N) mark[rr][cc] = true;
            }
        }

        // compute points from the marked 3x3 BEFORE removal
        char boardCopy[N][N];
        for (int r = 0; r < N; ++r) for (int c = 0; c < N; ++c) boardCopy[r][c] = board[r][c];

        int basePoints = calculatePointsFromMarks(boardCopy, mark);
        int specialBonus = 30; // special4 explosion +30
        int removed = removeMatches(board, mark);

        score += basePoints + specialBonus;

        applyGravity(board);
        ChainReaction(board, mark, score);

        movesLeft--;
        return true;
    }
    // handle special5 activation on swap (clears row and column where it lands)
    else if (special5Activated) {
        for (int r = 0; r < N; ++r) for (int c = 0; c < N; ++c) mark[r][c] = false;

        for (int col = 0; col < N; ++col) mark[actR][col] = true;
        for (int row = 0; row < N; ++row) mark[row][actC] = true;

        char boardCopy[N][N];
        for (int r = 0; r < N; ++r) for (int c = 0; c < N; ++c) boardCopy[r][c] = board[r][c];

        int basePoints = calculatePointsFromMarks(boardCopy, mark);
        int specialBonus = 60; // special5 explosion +60
        int removed = removeMatches(board, mark);

        score += basePoints + specialBonus;

        applyGravity(board);
        ChainReaction(board, mark, score);

        movesLeft--;
        return true;
    }
    else {
        // Normal behavior: check for matches after the swap
        if (findMatches(board, mark)) {
            // compute points BEFORE removing
            char boardCopy[N][N];
            for (int r = 0; r < N; ++r) for (int c = 0; c < N; ++c) boardCopy[r][c] = board[r][c];

            int basePoints = calculatePointsFromMarks(boardCopy, mark);

            int removed = removeMatches(board, mark);
            score += basePoints;

            applyGravity(board);
            ChainReaction(board, mark, score);

            movesLeft--;
            return true;
        }
        else {
            std::swap(board[r1][c1], board[r2][c2]);
            return false;
        }
    }
}

// ==========================================
// FILE HANDLING
// ==========================================

void saveGame() {
    ofstream outFile("save.txt");
    if (!outFile) {
        cout << "Error: Could not save game!" << endl;
        return;
    }

    outFile << score << endl;
    outFile << movesLeft << endl;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            outFile << board[i][j] << " ";
        }
        outFile << endl;
    }

    outFile.close();
    cout << "Game saved successfully!" << endl;
}

bool loadGame() {
    ifstream inFile("save.txt");
    if (!inFile) {
        cout << "No saved game found." << endl;
        return false;
    }

    inFile >> score;
    inFile >> movesLeft;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            inFile >> board[i][j];
        }
    }

    inFile.close();
    cout << "Game loaded successfully!" << endl;
    return true;
}

// ==========================================
// NO MOVES DETECTION & SHUFFLE
// ==========================================

bool hasValidMoves() {
    bool tempMark[N][N];

    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            if (c < N - 1) {
                std::swap(board[r][c], board[r][c + 1]);

                for (int i = 0; i < N; i++)
                    for (int j = 0; j < N; j++)
                        tempMark[i][j] = false;

                bool hasMatch = findMatches(board, tempMark);

                std::swap(board[r][c], board[r][c + 1]);

                if (hasMatch) {
                    return true;
                }
            }

            if (r < N - 1) {
                std::swap(board[r][c], board[r + 1][c]);

                for (int i = 0; i < N; i++)
                    for (int j = 0; j < N; j++)
                        tempMark[i][j] = false;

                bool hasMatch = findMatches(board, tempMark);

                std::swap(board[r][c], board[r + 1][c]);

                if (hasMatch) {
                    return true;
                }
            }
        }
    }
    return false;
}

void shuffleBoard() {
    cout << "No moves available! Shuffling board..." << endl;

    char candies[N * N];
    int index = 0;
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            char candy = board[r][c];
            if (isSpecial4(candy)) candy = special4ToNormal(candy);
            if (isSpecial5(candy)) candy = special5ToNormal(candy);
            candies[index++] = candy;
        }
    }

    for (int i = N * N - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        std::swap(candies[i], candies[j]);
    }

    index = 0;
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            board[r][c] = candies[index++];
        }
    }

    bool tempMark[N][N];
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            tempMark[i][j] = false;

    while (findMatches(board, tempMark)) {
        for (int r = 0; r < N; r++) {
            for (int c = 0; c < N; c++) {
                if (tempMark[r][c]) {
                    board[r][c] = randomCandy();
                }
            }
        }
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                tempMark[i][j] = false;
    }

    int attempts = 0;
    while (!hasValidMoves() && attempts < 3) {
        cout << "Still no moves, reshuffling..." << endl;
        for (int i = N * N - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            int r1 = i / N, c1 = i % N;
            int r2 = j / N, c2 = j % N;
            std::swap(board[r1][c1], board[r2][c2]);
        }
        attempts++;
    }
}

// ==========================================
// MAIN FUNCTION
// ==========================================

int main() {
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Candy Crush Final");
    srand((unsigned)time(0));

    // Load textures
    sf::Texture redTex, blueTex, greenTex, yellowTex, purpleTex, bgTex;
    sf::Texture special4Tex, special5Tex;

    if (!redTex.loadFromFile("redcandy.png")) return -1;
    if (!blueTex.loadFromFile("bluecandy.png")) return -1;
    if (!greenTex.loadFromFile("greencandy.png")) return -1;
    if (!yellowTex.loadFromFile("yellowcandy.png")) return -1;
    if (!purpleTex.loadFromFile("purplecandy.png")) return -1;

    if (!special4Tex.loadFromFile("specialcandy4.png")) {
        std::cerr << "Warning: Could not load specialcandy4.png" << std::endl;
    }
    if (!special5Tex.loadFromFile("specialcandy5.png")) {
        std::cerr << "Warning: Could not load specialcandy5.png" << std::endl;
    }

    if (!bgTex.loadFromFile("background.jpg")) {
        std::cerr << "Failed to load background" << std::endl;
    }

    sf::Sprite background(bgTex);
    sf::Vector2u textureSize = bgTex.getSize();
    float scaleX = 1.f, scaleY = 1.f;
    if (textureSize.x > 0 && textureSize.y > 0) {
        scaleX = 800.0f / textureSize.x;
        scaleY = 600.0f / textureSize.y;
    }
    background.setScale({ scaleX, scaleY });

    int cursorRow = 0;
    int cursorCol = 0;
    bool isSelected = false;
    int selectedRow = -1;
    int selectedCol = -1;

    float tileSize = 60.0f;
    float offsetX = 50.0f;
    float offsetY = 50.0f;

    sf::RectangleShape cursorBox(sf::Vector2f(tileSize, tileSize));
    cursorBox.setFillColor(sf::Color::Transparent);
    cursorBox.setOutlineColor(sf::Color::White);
    cursorBox.setOutlineThickness(3.0f);

    sf::RectangleShape boardBackdrop(sf::Vector2f(500.f, 500.f));
    boardBackdrop.setPosition({ 40.f, 40.f });
    boardBackdrop.setFillColor(sf::Color(255, 255, 255, 150));
    boardBackdrop.setOutlineColor(sf::Color::White);
    boardBackdrop.setOutlineThickness(5.0f);

    sf::Font font;
    bool fontLoaded = false;

    if (font.openFromFile("font.ttf")) {
        fontLoaded = true;
    }
    else if (font.openFromFile("arial.ttf")) {
        fontLoaded = true;
    }
    else if (font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        fontLoaded = true;
    }
    else if (font.openFromFile("Roboto-Regular.ttf")) {
        fontLoaded = true;
    }

    if (!fontLoaded) {
        std::cout << "ERROR: Could not load any font file!" << std::endl;
        return -1;
    }

    // Timer for each move
    const float MOVE_TIME_LIMIT = 10.0f; // seconds
    sf::Clock moveClock;
    bool moveTimerRunning = false;

    float candyScales[5][2];
    sf::Texture* textures[5] = { &redTex, &blueTex, &greenTex, &yellowTex, &purpleTex };

    for (int i = 0; i < 5; i++) {
        sf::Vector2u candySize = textures[i]->getSize();
        candyScales[i][0] = tileSize / candySize.x;
        candyScales[i][1] = tileSize / candySize.y;
    }

    // text objects for timer
    sf::Text timerLabel(font);
    timerLabel.setCharacterSize(18);
    timerLabel.setFillColor(sf::Color::White);
    timerLabel.setString("TIME");

    sf::Text timerValue(font);
    timerValue.setCharacterSize(28);
    timerValue.setFillColor(sf::Color::Red);
    timerValue.setOutlineColor(sf::Color::Black);
    timerValue.setOutlineThickness(2.0f);

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();

            if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>()) {

                if (currentState == MAIN_MENU) {
                    if (keyEvent->code == sf::Keyboard::Key::Up && menuSelection > 0) menuSelection--;
                    if (keyEvent->code == sf::Keyboard::Key::Down && menuSelection < 3) menuSelection++;

                    if (keyEvent->code == sf::Keyboard::Key::Enter) {
                        if (menuSelection == 0) {
                            currentState = DIFFICULTY_SELECT;
                            difficultySelection = 1;
                        }
                        else if (menuSelection == 1) {
                            if (loadGame()) {
                                currentState = PLAYING;
                                moveClock.restart();
                                moveTimerRunning = true;
                            }
                        }
                        else if (menuSelection == 2) {
                            currentState = HOW_TO_PLAY;
                        }
                        else if (menuSelection == 3) {
                            window.close();
                        }
                    }
                }

                else if (currentState == DIFFICULTY_SELECT) {
                    if (keyEvent->code == sf::Keyboard::Key::Up && difficultySelection > 0) difficultySelection--;
                    if (keyEvent->code == sf::Keyboard::Key::Down && difficultySelection < 2) difficultySelection++;

                    if (keyEvent->code == sf::Keyboard::Key::Enter) {
                        setDifficulty(difficultySelection);
                        initGame();
                        currentState = PLAYING;
                        moveClock.restart();
                        moveTimerRunning = true;
                    }

                    if (keyEvent->code == sf::Keyboard::Key::Escape) {
                        currentState = MAIN_MENU;
                    }
                }

                else if (currentState == HOW_TO_PLAY) {
                    if (keyEvent->code == sf::Keyboard::Key::Escape || keyEvent->code == sf::Keyboard::Key::Enter) {
                        currentState = MAIN_MENU;
                    }
                }

                else if (currentState == PLAYING) {
                    if (keyEvent->code == sf::Keyboard::Key::Up && cursorRow > 0) cursorRow--;
                    if (keyEvent->code == sf::Keyboard::Key::Down && cursorRow < N - 1) cursorRow++;
                    if (keyEvent->code == sf::Keyboard::Key::Left && cursorCol > 0) cursorCol--;
                    if (keyEvent->code == sf::Keyboard::Key::Right && cursorCol < N - 1) cursorCol++;

                    if (keyEvent->code == sf::Keyboard::Key::Enter || keyEvent->code == sf::Keyboard::Key::Space) {
                        if (!isSelected) {
                            isSelected = true;
                            selectedRow = cursorRow;
                            selectedCol = cursorCol;
                        }
                        else {
                            if (attemptMove(selectedRow, selectedCol, cursorRow, cursorCol)) {
                                std::cout << "Match Found! Score: " << score << " | Moves Left: " << movesLeft << std::endl;

                                // reset timer for next move
                                moveClock.restart();
                                moveTimerRunning = true;

                                if (score >= TARGET_SCORE) {
                                    currentState = GAME_WON;
                                    moveTimerRunning = false;
                                }
                                else if (movesLeft <= 0) {
                                    currentState = GAME_OVER;
                                    moveTimerRunning = false;
                                }
                                else {
                                    if (!hasValidMoves()) {
                                        std::cout << "=== NO VALID MOVES - SHUFFLING BOARD ===" << std::endl;
                                        shuffleBoard();
                                        std::cout << "=== SHUFFLE COMPLETE ===" << std::endl;
                                    }
                                }
                            }
                            else {
                                std::cout << "Invalid Move." << std::endl;
                            }
                            isSelected = false;
                        }
                    }

                    if (keyEvent->code == sf::Keyboard::Key::S) {
                        saveGame();
                    }

                    if (keyEvent->code == sf::Keyboard::Key::Escape) {
                        isSelected = false;
                        currentState = MAIN_MENU;
                        moveTimerRunning = false;
                    }
                }

                else if (currentState == GAME_OVER || currentState == GAME_WON) {
                    if (keyEvent->code == sf::Keyboard::Key::Up && menuSelection > 0) menuSelection--;
                    if (keyEvent->code == sf::Keyboard::Key::Down && menuSelection < 1) menuSelection++;

                    if (keyEvent->code == sf::Keyboard::Key::Enter) {
                        if (menuSelection == 0) {
                            currentState = DIFFICULTY_SELECT;
                            difficultySelection = 1;
                            menuSelection = 0;
                        }
                        else if (menuSelection == 1) {
                            currentState = MAIN_MENU;
                            menuSelection = 0;
                        }
                    }
                }
            }
        }

        // update timer and check expiration
        if (currentState == PLAYING && moveTimerRunning) {
            float elapsed = moveClock.getElapsedTime().asSeconds();
            float remaining = MOVE_TIME_LIMIT - elapsed;
            if (remaining <= 0.0f) {
                // time exceeded: end game
                currentState = GAME_OVER;
                moveTimerRunning = false;
                std::cout << "Time exceeded for a move. GAME OVER." << std::endl;
            }
        }

        window.clear(sf::Color::Black);
        window.draw(background);

        if (currentState == MAIN_MENU) {
            sf::Text titleText(font);
            titleText.setString("CANDY CRUSH");
            titleText.setCharacterSize(60);
            titleText.setFillColor(sf::Color::Yellow);
            titleText.setOutlineColor(sf::Color::Black);
            titleText.setOutlineThickness(3.0f);
            titleText.setPosition({ 200.f, 80.f });
            window.draw(titleText);

            string menuOptions[4] = { "New Game", "Load Game", "How to Play", "Exit" };
            for (int i = 0; i < 4; i++) {
                sf::Text option(font);
                option.setString(menuOptions[i]);
                option.setCharacterSize(30);
                option.setPosition({ 300.f, 200.f + (i * 60.f) });

                if (i == menuSelection) {
                    option.setFillColor(sf::Color::Yellow);
                    option.setOutlineColor(sf::Color::Black);
                    option.setOutlineThickness(2.0f);
                    option.setString("> " + menuOptions[i] + " <");
                }
                else {
                    option.setFillColor(sf::Color::White);
                }

                window.draw(option);
            }
        }

        else if (currentState == DIFFICULTY_SELECT) {
            sf::Text titleText(font);
            titleText.setString("SELECT DIFFICULTY");
            titleText.setCharacterSize(50);
            titleText.setFillColor(sf::Color::Yellow);
            titleText.setOutlineColor(sf::Color::Black);
            titleText.setOutlineThickness(3.0f);
            titleText.setPosition({ 150.f, 80.f });
            window.draw(titleText);

            string difficultyNames[3] = { "EASY", "MEDIUM", "HARD" };
            string difficultyDetails[3] = {
                "15 Moves | Target: 400",
                "12 Moves | Target: 500",
                "10 Moves | Target: 600"
            };
            sf::Color difficultyColors[3] = { sf::Color::Green, sf::Color::Yellow, sf::Color::Red };

            for (int i = 0; i < 3; i++) {
                sf::Text option(font);
                option.setString(difficultyNames[i]);
                option.setCharacterSize(35);
                option.setPosition({ 300.f, 200.f + (i * 100.f) });

                if (i == difficultySelection) {
                    option.setFillColor(difficultyColors[i]);
                    option.setOutlineColor(sf::Color::Black);
                    option.setOutlineThickness(2.0f);
                    option.setString("> " + difficultyNames[i] + " <");
                }
                else {
                    option.setFillColor(sf::Color::White);
                }
                window.draw(option);

                sf::Text details(font);
                details.setString(difficultyDetails[i]);
                details.setCharacterSize(20);
                details.setFillColor(sf::Color(200, 200, 200));
                details.setPosition({ 280.f, 240.f + (i * 100.f) });
                window.draw(details);
            }

            sf::Text instruction(font);
            instruction.setString("Press ENTER to start | ESC to go back");
            instruction.setCharacterSize(18);
            instruction.setFillColor(sf::Color::White);
            instruction.setPosition({ 180.f, 520.f });
            window.draw(instruction);
        }

        else if (currentState == HOW_TO_PLAY) {
            sf::Text titleText(font);
            titleText.setString("HOW TO PLAY");
            titleText.setCharacterSize(40);
            titleText.setFillColor(sf::Color::Yellow);
            titleText.setOutlineColor(sf::Color::Black);
            titleText.setOutlineThickness(2.0f);
            titleText.setPosition({ 250.f, 50.f });
            window.draw(titleText);

            string instructions[] = {
                "1. Match 3+ candies in a row/column",
                "2. Match 4 = Special4 (3x3 explosion)",
                "3. Match 5-6 = Special5 (row+column clear)",
                "4. Use Arrow Keys to move, ENTER to swap",
                "5. Reach target score to win!",
                "6. Press S to save, ESC for menu",
                "",
                "Press ENTER or ESC to go back"
            };

            for (int i = 0; i < 8; i++) {
                sf::Text line(font);
                line.setString(instructions[i]);
                line.setCharacterSize(20);
                line.setFillColor(sf::Color::White);
                line.setPosition({ 100.f, 120.f + (i * 40.f) });
                window.draw(line);
            }
        }

        else if (currentState == PLAYING) {
            window.draw(boardBackdrop);

            sf::Text scoreLabel(font);
            scoreLabel.setString("SCORE");
            scoreLabel.setCharacterSize(22);
            scoreLabel.setFillColor(sf::Color::White);
            scoreLabel.setPosition({ 560.f, 50.f });
            window.draw(scoreLabel);

            sf::Text scoreText(font);
            scoreText.setString(std::to_string(score));
            scoreText.setCharacterSize(28);
            scoreText.setFillColor(sf::Color::Yellow);
            scoreText.setOutlineColor(sf::Color::Black);
            scoreText.setOutlineThickness(2.0f);
            scoreText.setPosition({ 560.f, 80.f });
            window.draw(scoreText);

            sf::Text movesLabel(font);
            movesLabel.setString("MOVES LEFT");
            movesLabel.setCharacterSize(22);
            movesLabel.setFillColor(sf::Color::White);
            movesLabel.setPosition({ 560.f, 120.f });
            window.draw(movesLabel);

            sf::Text movesText(font);
            movesText.setString(std::to_string(movesLeft));
            movesText.setCharacterSize(28);
            movesText.setFillColor(sf::Color::Cyan);
            movesText.setOutlineColor(sf::Color::Black);
            movesText.setOutlineThickness(2.0f);
            movesText.setPosition({ 560.f, 150.f });
            window.draw(movesText);

            sf::Text targetLabel(font);
            targetLabel.setString("TARGET");
            targetLabel.setCharacterSize(22);
            targetLabel.setFillColor(sf::Color::White);
            targetLabel.setPosition({ 560.f, 190.f });
            window.draw(targetLabel);

            sf::Text targetText(font);
            targetText.setString(std::to_string(TARGET_SCORE));
            targetText.setCharacterSize(28);
            targetText.setFillColor(sf::Color::Green);
            targetText.setOutlineColor(sf::Color::Black);
            targetText.setOutlineThickness(2.0f);
            targetText.setPosition({ 560.f, 220.f });
            window.draw(targetText);

            // restore original timer positions (first position)
            timerLabel.setPosition({ 560.f, 370.f });
            window.draw(timerLabel);

            // compute remaining seconds and update value
            float remaining = 0.0f;
            if (moveTimerRunning) {
                remaining = MOVE_TIME_LIMIT - moveClock.getElapsedTime().asSeconds();
                if (remaining < 0) remaining = 0;
            }
            int secondsLeft = (int)ceil(remaining);
            timerValue.setString(to_string(secondsLeft) + "s");
            timerValue.setPosition({ 560.f, 395.f });
            window.draw(timerValue);

            // Draw the board
            for (int i = 0; i < N; i++) {
                for (int j = 0; j < N; j++) {
                    char candy = board[i][j];

                    if (candy == '0') continue;

                    sf::Texture* selectedTexture = nullptr;
                    int texIndex = -1;
                    bool useSpecialTexture = false;

                    if (isSpecial4(candy)) {
                        selectedTexture = &special4Tex;
                        useSpecialTexture = true;
                    }
                    else if (isSpecial5(candy)) {
                        selectedTexture = &special5Tex;
                        useSpecialTexture = true;
                    }
                    else {
                        char color = baseColor(candy);

                        if (color == '@') { selectedTexture = &redTex; texIndex = 0; }
                        else if (color == '#') { selectedTexture = &blueTex; texIndex = 1; }
                        else if (color == '$') { selectedTexture = &greenTex; texIndex = 2; }
                        else if (color == '%') { selectedTexture = &yellowTex; texIndex = 3; }
                        else if (color == '&') { selectedTexture = &purpleTex; texIndex = 4; }
                        else continue;
                    }

                    sf::Sprite candySprite(*selectedTexture);

                    if (useSpecialTexture) {
                        sf::Vector2u specialSize = selectedTexture->getSize();
                        float scaleX = tileSize / specialSize.x;
                        float scaleY = tileSize / specialSize.y;
                        candySprite.setScale({ scaleX, scaleY });
                    }
                    else if (texIndex >= 0) {
                        candySprite.setScale({ candyScales[texIndex][0], candyScales[texIndex][1] });
                    }

                    candySprite.setPosition({ offsetX + (j * tileSize), offsetY + (i * tileSize) });

                    if (isSpecial4(candy) || isSpecial5(candy)) {
                        candySprite.setColor(sf::Color(255, 255, 255, 200));
                    }
                    else {
                        candySprite.setColor(sf::Color::White);
                    }

                    window.draw(candySprite);
                }
            }

            if (isSelected) {
                cursorBox.setPosition({ offsetX + (selectedCol * tileSize), offsetY + (selectedRow * tileSize) });
                cursorBox.setOutlineColor(sf::Color::Red);
                window.draw(cursorBox);
            }

            cursorBox.setPosition({ offsetX + (cursorCol * tileSize), offsetY + (cursorRow * tileSize) });
            cursorBox.setOutlineColor(sf::Color::White);
            window.draw(cursorBox);
        }

        else if (currentState == GAME_OVER) {
            sf::Text gameOverText(font);
            gameOverText.setString("GAME OVER!");
            gameOverText.setCharacterSize(60);
            gameOverText.setFillColor(sf::Color::Red);
            gameOverText.setOutlineColor(sf::Color::Black);
            gameOverText.setOutlineThickness(3.0f);
            gameOverText.setPosition({ 200.f, 100.f });
            window.draw(gameOverText);

            sf::Text finalScore(font);
            finalScore.setString("Final Score: " + std::to_string(score));
            finalScore.setCharacterSize(30);
            finalScore.setFillColor(sf::Color::White);
            finalScore.setPosition({ 250.f, 200.f });
            window.draw(finalScore);

            sf::Text targetInfo(font);
            targetInfo.setString("Target was: " + std::to_string(TARGET_SCORE));
            targetInfo.setCharacterSize(25);
            targetInfo.setFillColor(sf::Color::Yellow);
            targetInfo.setPosition({ 250.f, 250.f });
            window.draw(targetInfo);

            string options[2] = { "Play Again", "Main Menu" };
            for (int i = 0; i < 2; i++) {
                sf::Text option(font);
                option.setString(options[i]);
                option.setCharacterSize(30);
                option.setPosition({ 300.f, 320.f + (i * 50.f) });

                if (i == menuSelection) {
                    option.setFillColor(sf::Color::Yellow);
                    option.setString("> " + options[i] + " <");
                }
                else {
                    option.setFillColor(sf::Color::White);
                }

                window.draw(option);
            }
        }

        else if (currentState == GAME_WON) {
            sf::Text winText(font);
            winText.setString("YOU WIN!");
            winText.setCharacterSize(60);
            winText.setFillColor(sf::Color::Green);
            winText.setOutlineColor(sf::Color::Yellow);
            winText.setOutlineThickness(3.0f);
            winText.setPosition({ 250.f, 100.f });
            window.draw(winText);

            sf::Text finalScore(font);
            finalScore.setString("Final Score: " + std::to_string(score));
            finalScore.setCharacterSize(30);
            finalScore.setFillColor(sf::Color::White);
            finalScore.setPosition({ 250.f, 200.f });
            window.draw(finalScore);

            sf::Text movesInfo(font);
            movesInfo.setString("Moves Left: " + std::to_string(movesLeft));
            movesInfo.setCharacterSize(25);
            movesInfo.setFillColor(sf::Color::Cyan);
            movesInfo.setPosition({ 250.f, 250.f });
            window.draw(movesInfo);

            string options[2] = { "Play Again", "Main Menu" };
            for (int i = 0; i < 2; i++) {
                sf::Text option(font);
                option.setString(options[i]);
                option.setCharacterSize(30);
                option.setPosition({ 300.f, 320.f + (i * 50.f) });

                if (i == menuSelection) {
                    option.setFillColor(sf::Color::Yellow);
                    option.setString("> " + options[i] + " <");
                }
                else {
                    option.setFillColor(sf::Color::White);
                }

                window.draw(option);
            }
        }

        window.display();
    }

    return 0;
}