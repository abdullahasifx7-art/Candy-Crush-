//// CandyCrush.cpp - Complete game using basic C++ concepts only
//#include <SFML/Graphics.hpp>
//#include <SFML/Audio.hpp>
//#include <iostream>
//#include <fstream>
//#include <ctime>
//#include <cstdlib>
//#include <string>
//#include <sstream>
//
//using namespace std;
//
//// Constants
//const int WINDOW_WIDTH = 800;
//const int WINDOW_HEIGHT = 600;
//const int MAX_ROWS = 10;
//const int MAX_COLS = 10;
//const int TILE_SIZE = 50;
//const int CANDY_TYPES = 6;
//const int MAX_HIGH_SCORES = 5;
//
//// Game states
//enum GameState { MENU, PLAYING, HOW_TO_PLAY, GAME_OVER, HIGH_SCORES };
//
//// Global variables
//sf::RenderWindow window;
//GameState currentState = MENU;
//
//// Game board
//int board[MAX_ROWS][MAX_COLS];
//int tempBoard[MAX_ROWS][MAX_COLS];
//
//// Game variables
//int score = 0;
//int movesLeft = 20;
//int targetScore = 500;
//int selectedRow = -1, selectedCol = -1;
//int boardRows = 8, boardCols = 8;
//bool gameWon = false;
//bool musicEnabled = true;
//bool soundEnabled = true;
//
//// Colors for candies
//sf::Color candyColors[CANDY_TYPES] = {
//    sf::Color::Red,
//    sf::Color::Green,
//    sf::Color::Blue,
//    sf::Color::Yellow,
//    sf::Color::Magenta,
//    sf::Color::Cyan
//};
//
//// High scores
//struct HighScore {
//    string name;
//    int score;
//};
//HighScore highScores[MAX_HIGH_SCORES];
//
//// SFML resources
//sf::Font font;
//sf::RectangleShape tiles[MAX_ROWS][MAX_COLS];
//sf::Music bgMusic;
//sf::SoundBuffer swapSoundBuffer, matchSoundBuffer;
//sf::Sound swapSound, matchSound;
//
//// Function declarations
//void initializeGame();
//void initializeBoard();
//void drawBoard();
//void drawMenu();
//void drawHowToPlay();
//void drawGameOver();
//void drawHighScores();
//void handleMenuInput(sf::Event& event);
//void handleGameInput(sf::Event& event);
//void swapTiles(int r1, int c1, int r2, int c2);
//bool checkMatches();
//void removeMatches();
//void dropCandies();
//void generateNewCandies();
//bool hasValidMoves();
//void shuffleBoard();
//void saveGame();
//bool loadGame();
//void saveHighScore();
//void loadHighScores();
//void drawText(float x, float y, const string& text, int size = 30, sf::Color color = sf::Color::White);
//void resetGame();
//int min(int a, int b) { return (a < b) ? a : b; }
//int max(int a, int b) { return (a > b) ? a : b; }
//
//int main() {
//    // Initialize random seed
//    srand(time(0));
//
//    // Create window
//    window.create(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Candy Crush");
//    window.setFramerateLimit(60);
//
//    // Load font
//    if (!font.loadFromFile("arial.ttf")) {
//        cout << "Error loading font! Using default." << endl;
//        // Create default font (SFML doesn't have built-in default font)
//    }
//
//    // Initialize sound buffers
//    // Note: You need to provide these sound files or comment out this section
//    /*
//    if (!swapSoundBuffer.loadFromFile("swap.wav")) {
//        cout << "Error loading swap sound!" << endl;
//    }
//    if (!matchSoundBuffer.loadFromFile("match.wav")) {
//        cout << "Error loading match sound!" << endl;
//    }
//    swapSound.setBuffer(swapSoundBuffer);
//    matchSound.setBuffer(matchSoundBuffer);
//    */
//
//    // Load background music
//    /*
//    if (!bgMusic.openFromFile("bg_music.wav")) {
//        cout << "Error loading background music!" << endl;
//    }
//    bgMusic.setLoop(true);
//    if (musicEnabled) bgMusic.play();
//    */
//
//    // Load high scores
//    loadHighScores();
//
//    // Initialize game
//    initializeGame();
//
//    // Main game loop
//    while (window.isOpen()) {
//        sf::Event event;
//        while (window.pollEvent(event)) {
//            if (event.type == sf::Event::Closed)
//                window.close();
//
//            // Handle input based on current state
//            switch (currentState) {
//            case MENU:
//                handleMenuInput(event);
//                break;
//            case PLAYING:
//                handleGameInput(event);
//                break;
//            case HOW_TO_PLAY:
//                if (event.type == sf::Event::KeyPressed ||
//                    event.type == sf::Event::MouseButtonPressed) {
//                    currentState = MENU;
//                }
//                break;
//            case GAME_OVER:
//                if (event.type == sf::Event::KeyPressed) {
//                    if (event.key.code == sf::Keyboard::R) {
//                        resetGame();
//                        currentState = PLAYING;
//                    }
//                    else if (event.key.code == sf::Keyboard::M) {
//                        currentState = MENU;
//                    }
//                }
//                break;
//            case HIGH_SCORES:
//                if (event.type == sf::Event::KeyPressed ||
//                    event.type == sf::Event::MouseButtonPressed) {
//                    currentState = MENU;
//                }
//                break;
//            }
//        }
//
//        // Clear window
//        window.clear(sf::Color(30, 30, 45));
//
//        // Draw based on current state
//        switch (currentState) {
//        case MENU:
//            drawMenu();
//            break;
//        case PLAYING:
//            drawBoard();
//            // Check for win/lose conditions
//            if (score >= targetScore) {
//                gameWon = true;
//                saveHighScore();
//                currentState = GAME_OVER;
//            }
//            else if (movesLeft <= 0) {
//                gameWon = false;
//                currentState = GAME_OVER;
//            }
//            break;
//        case HOW_TO_PLAY:
//            drawHowToPlay();
//            break;
//        case GAME_OVER:
//            drawGameOver();
//            break;
//        case HIGH_SCORES:
//            drawHighScores();
//            break;
//        }
//
//        // Display
//        window.display();
//    }
//
//    return 0;
//}
//
//void initializeGame() {
//    score = 0;
//    movesLeft = 20;
//    selectedRow = -1;
//    selectedCol = -1;
//    gameWon = false;
//    initializeBoard();
//}
//
//void initializeBoard() {
//    // Fill board with random candies (0-5)
//    for (int i = 0; i < boardRows; i++) {
//        for (int j = 0; j < boardCols; j++) {
//            board[i][j] = rand() % CANDY_TYPES;
//        }
//    }
//
//    // Make sure no initial matches
//    while (checkMatches()) {
//        shuffleBoard();
//    }
//
//    // Initialize tile shapes
//    int startX = (WINDOW_WIDTH - boardCols * TILE_SIZE) / 2;
//    int startY = 100;
//
//    for (int i = 0; i < boardRows; i++) {
//        for (int j = 0; j < boardCols; j++) {
//            tiles[i][j].setSize(sf::Vector2f(TILE_SIZE - 2, TILE_SIZE - 2));
//            tiles[i][j].setPosition(startX + j * TILE_SIZE, startY + i * TILE_SIZE);
//        }
//    }
//}
//
//void drawBoard() {
//    // Draw title
//    drawText(WINDOW_WIDTH / 2, 30, "CANDY CRUSH", 40, sf::Color::Yellow);
//
//    // Draw score and moves
//    drawText(100, 50, "Score: " + to_string(score), 24, sf::Color::White);
//    drawText(100, 80, "Moves: " + to_string(movesLeft), 24, sf::Color::White);
//    drawText(100, 110, "Target: " + to_string(targetScore), 24, sf::Color::Green);
//
//    // Draw buttons
//    sf::RectangleShape saveButton(sf::Vector2f(120, 40));
//    saveButton.setPosition(WINDOW_WIDTH - 150, 50);
//    saveButton.setFillColor(sf::Color(70, 130, 180));
//    window.draw(saveButton);
//    drawText(WINDOW_WIDTH - 90, 60, "SAVE", 20, sf::Color::White);
//
//    sf::RectangleShape menuButton(sf::Vector2f(120, 40));
//    menuButton.setPosition(WINDOW_WIDTH - 150, 100);
//    menuButton.setFillColor(sf::Color(70, 130, 180));
//    window.draw(menuButton);
//    drawText(WINDOW_WIDTH - 120, 110, "MAIN MENU", 20, sf::Color::White);
//
//    // Calculate board position
//    int startX = (WINDOW_WIDTH - boardCols * TILE_SIZE) / 2;
//    int startY = 100;
//
//    // Draw board background
//    sf::RectangleShape boardBg(sf::Vector2f(boardCols * TILE_SIZE + 4, boardRows * TILE_SIZE + 4));
//    boardBg.setPosition(startX - 2, startY - 2);
//    boardBg.setFillColor(sf::Color(50, 50, 70));
//    window.draw(boardBg);
//
//    // Draw candies
//    for (int i = 0; i < boardRows; i++) {
//        for (int j = 0; j < boardCols; j++) {
//            // Set candy color
//            tiles[i][j].setFillColor(candyColors[board[i][j]]);
//
//            // Highlight selected tile
//            if (i == selectedRow && j == selectedCol) {
//                tiles[i][j].setOutlineThickness(3);
//                tiles[i][j].setOutlineColor(sf::Color::White);
//            }
//            else {
//                tiles[i][j].setOutlineThickness(0);
//            }
//
//            window.draw(tiles[i][j]);
//
//            // Draw candy number (for debugging/visualization)
//            drawText(tiles[i][j].getPosition().x + TILE_SIZE / 2 - 5,
//                tiles[i][j].getPosition().y + TILE_SIZE / 2 - 10,
//                to_string(board[i][j] + 1), 18, sf::Color::Black);
//        }
//    }
//
//    // Draw instructions
//    drawText(WINDOW_WIDTH / 2, 500, "Click two adjacent candies to swap", 20, sf::Color::White);
//}
//
//void drawMenu() {
//    drawText(WINDOW_WIDTH / 2, 80, "CANDY CRUSH", 50, sf::Color::Yellow);
//
//    // Menu options
//    string menuItems[] = { "START GAME", "HOW TO PLAY", "HIGH SCORES", "EXIT" };
//    int numItems = 4;
//
//    for (int i = 0; i < numItems; i++) {
//        sf::RectangleShape button(sf::Vector2f(300, 60));
//        button.setPosition(WINDOW_WIDTH / 2 - 150, 180 + i * 80);
//        button.setFillColor(sf::Color(70, 130, 180));
//
//        // Highlight on hover
//        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
//        if (button.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
//            button.setFillColor(sf::Color(100, 160, 210));
//        }
//
//        window.draw(button);
//        drawText(WINDOW_WIDTH / 2, 210 + i * 80, menuItems[i], 30, sf::Color::White);
//    }
//
//    // Draw current high score
//    drawText(WINDOW_WIDTH / 2, 500, "High Score: " + to_string(highScores[0].score), 24, sf::Color::Green);
//}
//
//void drawHowToPlay() {
//    drawText(WINDOW_WIDTH / 2, 50, "HOW TO PLAY", 40, sf::Color::Yellow);
//
//    string instructions[] = {
//        "1. Click on a candy to select it",
//        "2. Click on an adjacent candy to swap",
//        "3. Match 3 or more candies of the same color",
//        "4. Score points for each match:",
//        "   - 3 candies: 10 points",
//        "   - 4 candies: 20 points",
//        "   - 5 candies: 30 points",
//        "5. You have limited moves",
//        "6. Reach the target score to win!",
//        "",
//        "Press any key to return to menu"
//    };
//
//    for (int i = 0; i < 11; i++) {
//        drawText(100, 120 + i * 35, instructions[i], 22, sf::Color::White);
//    }
//}
//
//void drawGameOver() {
//    string title = gameWon ? "YOU WIN!" : "GAME OVER";
//    sf::Color titleColor = gameWon ? sf::Color::Green : sf::Color::Red;
//
//    drawText(WINDOW_WIDTH / 2, 100, title, 50, titleColor);
//    drawText(WINDOW_WIDTH / 2, 180, "Final Score: " + to_string(score), 40, sf::Color::Yellow);
//
//    if (gameWon) {
//        drawText(WINDOW_WIDTH / 2, 250, "Congratulations!", 30, sf::Color::Green);
//    }
//    else {
//        drawText(WINDOW_WIDTH / 2, 250, "Better luck next time!", 30, sf::Color::White);
//    }
//
//    // Options
//    drawText(WINDOW_WIDTH / 2, 350, "Press R to Restart", 28, sf::Color::Cyan);
//    drawText(WINDOW_WIDTH / 2, 400, "Press M for Main Menu", 28, sf::Color::Cyan);
//}
//
//void drawHighScores() {
//    drawText(WINDOW_WIDTH / 2, 50, "HIGH SCORES", 40, sf::Color::Yellow);
//
//    for (int i = 0; i < MAX_HIGH_SCORES; i++) {
//        string scoreText = to_string(i + 1) + ". " + highScores[i].name + " - " + to_string(highScores[i].score);
//        drawText(WINDOW_WIDTH / 2, 120 + i * 50, scoreText, 30, sf::Color::White);
//    }
//
//    drawText(WINDOW_WIDTH / 2, 500, "Press any key to return", 24, sf::Color::Cyan);
//}
//
//void handleMenuInput(sf::Event& event) {
//    if (event.type == sf::Event::MouseButtonPressed) {
//        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
//
//        // Check menu buttons
//        int startY = 180;
//        for (int i = 0; i < 4; i++) {
//            sf::FloatRect buttonRect(WINDOW_WIDTH / 2 - 150, startY + i * 80, 300, 60);
//            if (buttonRect.contains(mousePos.x, mousePos.y)) {
//                switch (i) {
//                case 0: // START GAME
//                    resetGame();
//                    currentState = PLAYING;
//                    break;
//                case 1: // HOW TO PLAY
//                    currentState = HOW_TO_PLAY;
//                    break;
//                case 2: // HIGH SCORES
//                    currentState = HIGH_SCORES;
//                    break;
//                case 3: // EXIT
//                    window.close();
//                    break;
//                }
//                break;
//            }
//        }
//    }
//}
//
//void handleGameInput(sf::Event& event) {
//    if (event.type == sf::Event::MouseButtonPressed) {
//        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
//
//        // Check Save button
//        sf::FloatRect saveButton(WINDOW_WIDTH - 150, 50, 120, 40);
//        if (saveButton.contains(mousePos.x, mousePos.y)) {
//            saveGame();
//            currentState = MENU;
//            return;
//        }
//
//        // Check Menu button
//        sf::FloatRect menuButton(WINDOW_WIDTH - 150, 100, 120, 40);
//        if (menuButton.contains(mousePos.x, mousePos.y)) {
//            currentState = MENU;
//            return;
//        }
//
//        // Check board tiles
//        int startX = (WINDOW_WIDTH - boardCols * TILE_SIZE) / 2;
//        int startY = 100;
//
//        for (int i = 0; i < boardRows; i++) {
//            for (int j = 0; j < boardCols; j++) {
//                sf::FloatRect tileRect(startX + j * TILE_SIZE, startY + i * TILE_SIZE, TILE_SIZE, TILE_SIZE);
//                if (tileRect.contains(mousePos.x, mousePos.y)) {
//                    if (selectedRow == -1 && selectedCol == -1) {
//                        // First selection
//                        selectedRow = i;
//                        selectedCol = j;
//                    }
//                    else {
//                        // Second selection - check if adjacent
//                        bool isAdjacent = (abs(selectedRow - i) == 1 && selectedCol == j) ||
//                            (abs(selectedCol - j) == 1 && selectedRow == i);
//
//                        if (isAdjacent) {
//                            // Swap and check for matches
//                            swapTiles(selectedRow, selectedCol, i, j);
//
//                            if (checkMatches()) {
//                                movesLeft--;
//                                removeMatches();
//
//                                // Play match sound
//                                if (soundEnabled) matchSound.play();
//                            }
//                            else {
//                                // Swap back if no match
//                                swapTiles(selectedRow, selectedCol, i, j);
//                            }
//
//                            selectedRow = -1;
//                            selectedCol = -1;
//                        }
//                        else {
//                            // Select new tile
//                            selectedRow = i;
//                            selectedCol = j;
//                        }
//                    }
//                    return;
//                }
//            }
//        }
//
//        // Clicked outside - deselect
//        selectedRow = -1;
//        selectedCol = -1;
//    }
//}
//
//void swapTiles(int r1, int c1, int r2, int c2) {
//    int temp = board[r1][c1];
//    board[r1][c1] = board[r2][c2];
//    board[r2][c2] = temp;
//
//    // Play swap sound
//    if (soundEnabled) swapSound.play();
//}
//
//bool checkMatches() {
//    bool foundMatch = false;
//
//    // Check horizontal matches
//    for (int i = 0; i < boardRows; i++) {
//        for (int j = 0; j < boardCols - 2; j++) {
//            if (board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2]) {
//                // Count how many in a row
//                int matchLength = 3;
//                while (j + matchLength < boardCols && board[i][j] == board[i][j + matchLength]) {
//                    matchLength++;
//                }
//
//                // Add score based on match length
//                if (matchLength == 3) score += 10;
//                else if (matchLength == 4) score += 20;
//                else if (matchLength >= 5) score += 30;
//
//                foundMatch = true;
//                j += matchLength - 1; // Skip matched tiles
//            }
//        }
//    }
//
//    // Check vertical matches
//    for (int j = 0; j < boardCols; j++) {
//        for (int i = 0; i < boardRows - 2; i++) {
//            if (board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j]) {
//                // Count how many in a column
//                int matchLength = 3;
//                while (i + matchLength < boardRows && board[i][j] == board[i + matchLength][j]) {
//                    matchLength++;
//                }
//
//                // Add score based on match length
//                if (matchLength == 3) score += 10;
//                else if (matchLength == 4) score += 20;
//                else if (matchLength >= 5) score += 30;
//
//                foundMatch = true;
//                i += matchLength - 1; // Skip matched tiles
//            }
//        }
//    }
//
//    return foundMatch;
//}
//
//void removeMatches() {
//    // Create a copy to mark matches
//    bool toRemove[MAX_ROWS][MAX_COLS] = { false };
//
//    // Mark horizontal matches
//    for (int i = 0; i < boardRows; i++) {
//        for (int j = 0; j < boardCols - 2; j++) {
//            if (board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2]) {
//                int candyType = board[i][j];
//                int k = j;
//                while (k < boardCols && board[i][k] == candyType) {
//                    toRemove[i][k] = true;
//                    k++;
//                }
//                j = k - 1;
//            }
//        }
//    }
//
//    // Mark vertical matches
//    for (int j = 0; j < boardCols; j++) {
//        for (int i = 0; i < boardRows - 2; i++) {
//            if (board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j]) {
//                int candyType = board[i][j];
//                int k = i;
//                while (k < boardRows && board[k][j] == candyType) {
//                    toRemove[k][j] = true;
//                    k++;
//                }
//                i = k - 1;
//            }
//        }
//    }
//
//    // Remove marked candies
//    for (int i = 0; i < boardRows; i++) {
//        for (int j = 0; j < boardCols; j++) {
//            if (toRemove[i][j]) {
//                board[i][j] = -1; // Mark as empty
//            }
//        }
//    }
//
//    // Drop candies and generate new ones
//    dropCandies();
//    generateNewCandies();
//
//    // Check for chain reactions
//    while (checkMatches()) {
//        removeMatches();
//    }
//
//    // Check if no moves left
//    if (!hasValidMoves()) {
//        shuffleBoard();
//    }
//}
//
//void dropCandies() {
//    for (int j = 0; j < boardCols; j++) {
//        // Move candies down
//        for (int i = boardRows - 1; i >= 0; i--) {
//            if (board[i][j] == -1) {
//                // Find candy above to drop
//                int k = i - 1;
//                while (k >= 0 && board[k][j] == -1) {
//                    k--;
//                }
//
//                if (k >= 0) {
//                    board[i][j] = board[k][j];
//                    board[k][j] = -1;
//                }
//            }
//        }
//    }
//}
//
//void generateNewCandies() {
//    // Fill empty spots with new candies
//    for (int i = 0; i < boardRows; i++) {
//        for (int j = 0; j < boardCols; j++) {
//            if (board[i][j] == -1) {
//                board[i][j] = rand() % CANDY_TYPES;
//            }
//        }
//    }
//}
//
//bool hasValidMoves() {
//    // Make a copy of the board
//    int tempBoard[MAX_ROWS][MAX_COLS];
//    for (int i = 0; i < boardRows; i++) {
//        for (int j = 0; j < boardCols; j++) {
//            tempBoard[i][j] = board[i][j];
//        }
//    }
//
//    // Check all possible swaps
//    for (int i = 0; i < boardRows; i++) {
//        for (int j = 0; j < boardCols; j++) {
//            // Check right swap
//            if (j < boardCols - 1) {
//                int temp = tempBoard[i][j];
//                tempBoard[i][j] = tempBoard[i][j + 1];
//                tempBoard[i][j + 1] = temp;
//
//                // Check for matches
//                bool matchFound = false;
//
//                // Check around swapped tiles
//                for (int r = max(0, i - 2); r <= min(boardRows - 1, i + 2) && !matchFound; r++) {
//                    for (int c = max(0, j - 2); c <= min(boardCols - 1, j + 3) && !matchFound; c++) {
//                        // Check horizontal
//                        if (c < boardCols - 2) {
//                            if (tempBoard[r][c] == tempBoard[r][c + 1] &&
//                                tempBoard[r][c] == tempBoard[r][c + 2]) {
//                                matchFound = true;
//                            }
//                        }
//                        // Check vertical
//                        if (r < boardRows - 2) {
//                            if (tempBoard[r][c] == tempBoard[r + 1][c] &&
//                                tempBoard[r][c] == tempBoard[r + 2][c]) {
//                                matchFound = true;
//                            }
//                        }
//                    }
//                }
//
//                // Swap back
//                temp = tempBoard[i][j];
//                tempBoard[i][j] = tempBoard[i][j + 1];
//                tempBoard[i][j + 1] = temp;
//
//                if (matchFound) return true;
//            }
//
//            // Check down swap
//            if (i < boardRows - 1) {
//                int temp = tempBoard[i][j];
//                tempBoard[i][j] = tempBoard[i + 1][j];
//                tempBoard[i + 1][j] = temp;
//
//                // Check for matches
//                bool matchFound = false;
//
//                // Check around swapped tiles
//                for (int r = max(0, i - 2); r <= min(boardRows - 1, i + 3) && !matchFound; r++) {
//                    for (int c = max(0, j - 2); c <= min(boardCols - 1, j + 2) && !matchFound; c++) {
//                        // Check horizontal
//                        if (c < boardCols - 2) {
//                            if (tempBoard[r][c] == tempBoard[r][c + 1] &&
//                                tempBoard[r][c] == tempBoard[r][c + 2]) {
//                                matchFound = true;
//                            }
//                        }
//                        // Check vertical
//                        if (r < boardRows - 2) {
//                            if (tempBoard[r][c] == tempBoard[r + 1][c] &&
//                                tempBoard[r][c] == tempBoard[r + 2][c]) {
//                                matchFound = true;
//                            }
//                        }
//                    }
//                }
//
//                // Swap back
//                temp = tempBoard[i][j];
//                tempBoard[i][j] = tempBoard[i + 1][j];
//                tempBoard[i + 1][j] = temp;
//
//                if (matchFound) return true;
//            }
//        }
//    }
//
//    return false;
//}
//
//void shuffleBoard() {
//    // Create a flat array of all candies
//    int candies[MAX_ROWS * MAX_COLS];
//    int index = 0;
//
//    for (int i = 0; i < boardRows; i++) {
//        for (int j = 0; j < boardCols; j++) {
//            candies[index++] = board[i][j];
//        }
//    }
//
//    // Shuffle using Fisher-Yates
//    for (int i = boardRows * boardCols - 1; i > 0; i--) {
//        int j = rand() % (i + 1);
//        int temp = candies[i];
//        candies[i] = candies[j];
//        candies[j] = temp;
//    }
//
//    // Put back in board
//    index = 0;
//    for (int i = 0; i < boardRows; i++) {
//        for (int j = 0; j < boardCols; j++) {
//            board[i][j] = candies[index++];
//        }
//    }
//
//    // Make sure no matches after shuffle
//    while (checkMatches()) {
//        shuffleBoard();
//    }
//}
//
//void saveGame() {
//    ofstream file("save.txt");
//    if (file.is_open()) {
//        // Save board size
//        file << boardRows << " " << boardCols << endl;
//
//        // Save board
//        for (int i = 0; i < boardRows; i++) {
//            for (int j = 0; j < boardCols; j++) {
//                file << board[i][j] << " ";
//            }
//            file << endl;
//        }
//
//        // Save game state
//        file << score << endl;
//        file << movesLeft << endl;
//        file << targetScore << endl;
//
//        file.close();
//        cout << "Game saved successfully!" << endl;
//    }
//    else {
//        cout << "Error saving game!" << endl;
//    }
//}
//
//bool loadGame() {
//    ifstream file("save.txt");
//    if (file.is_open()) {
//        // Load board size
//        file >> boardRows >> boardCols;
//
//        // Load board
//        for (int i = 0; i < boardRows; i++) {
//            for (int j = 0; j < boardCols; j++) {
//                file >> board[i][j];
//            }
//        }
//
//        // Load game state
//        file >> score;
//        file >> movesLeft;
//        file >> targetScore;
//
//        file.close();
//        cout << "Game loaded successfully!" << endl;
//        return true;
//    }
//    else {
//        cout << "No saved game found!" << endl;
//        return false;
//    }
//}
//
//void saveHighScore() {
//    // Check if score qualifies for high scores
//    if (score > highScores[MAX_HIGH_SCORES - 1].score) {
//        // Insert new score
//        int pos = MAX_HIGH_SCORES - 1;
//        while (pos > 0 && score > highScores[pos - 1].score) {
//            highScores[pos] = highScores[pos - 1];
//            pos--;
//        }
//
//        // Set new score
//        highScores[pos].name = "Player";
//        highScores[pos].score = score;
//
//        // Save to file
//        ofstream file("highscores.txt");
//        if (file.is_open()) {
//            for (int i = 0; i < MAX_HIGH_SCORES; i++) {
//                file << highScores[i].name << " " << highScores[i].score << endl;
//            }
//            file.close();
//        }
//    }
//}
//
//void loadHighScores() {
//    // Initialize default high scores
//    for (int i = 0; i < MAX_HIGH_SCORES; i++) {
//        highScores[i].name = "Player" + to_string(i + 1);
//        highScores[i].score = (MAX_HIGH_SCORES - i) * 100;
//    }
//
//    // Try to load from file
//    ifstream file("highscores.txt");
//    if (file.is_open()) {
//        for (int i = 0; i < MAX_HIGH_SCORES; i++) {
//            file >> highScores[i].name >> highScores[i].score;
//        }
//        file.close();
//    }
//}
//
//void drawText(float x, float y, const string& text, int size, sf::Color color) {
//    sf::Text textObj;
//    textObj.setFont(font);
//    textObj.setString(text);
//    textObj.setCharacterSize(size);
//    textObj.setFillColor(color);
//
//    // Center the text
//    sf::FloatRect textRect = textObj.getLocalBounds();
//    textObj.setOrigin(textRect.width / 2, textRect.height / 2);
//    textObj.setPosition(x, y);
//
//    window.draw(textObj);
//}
//
//void resetGame() {
//    initializeGame();
//}