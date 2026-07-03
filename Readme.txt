CANDY CRUSH GAME
================

Description:
A Candy Crush-like matching game implemented in C++ with SFML.
Features special candies, chain reactions, difficulty levels,
save/load functionality, and move timer.

Features:
1. Main Menu with multiple options
2. Three Difficulty Levels (Easy/Medium/Hard)
3. Special Candies:
   - Special4 (3x3 explosion): Match 4 in a row
   - Special5 (row+column clear): Match 5-6 in a row
4. Chain Reaction System
5. Save/Load Game Functionality
6. Move Timer (10 seconds per move)
7. No-Moves Detection with Auto-Shuffle
8. Game States: Menu, Playing, Game Over, Win

Controls:
- Arrow Keys: Navigate cursor/menu
- Enter/Space: Select candy/menu option
- S: Save game
- ESC: Return to menu
- Mouse: Not supported (keyboard only)

Game Rules:
- Match 3+ candies to score points
- Reach target score before moves run out
- Each move has 10-second time limit
- Special candies created by matching 4+ candies
- Special candies explode when activated by swapping

Scoring:
- 3-match: +10 points
- 4-match: +20 points + Special4 candy
- 5-match: +30 points + Special5 candy
- Special4 activation: +30 bonus
- Special5 activation: +60 bonus

Difficulty Settings:
- Easy: 15 moves, target 400
- Medium: 12 moves, target 500
- Hard: 10 moves, target 600

Required Files:
- redcandy.png, bluecandy.png, greencandy.png
- yellowcandy.png, purplecandy.png
- specialcandy4.png, specialcandy5.png
- background.jpg
- font.ttf (or arial.ttf)

Compilation:
Compile with: g++ -o CandyCrush main.cpp -lsfml-graphics -lsfml-window -lsfml-system

Known Issues:
- Special candy textures may not load if files are missing
- Font loading tries multiple fallback paths
- Save file "save.txt" is created in executable directory

Author: [Your Name]
Roll Number: [Your Roll Number]
Date: December 2024