#define _CRT_SECURE_NO_WARNINGS

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>

#include <ctime>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <iostream>

const int GRID_COLS = 10;
const int GRID_ROWS = 20;            
const int TILE_SIZE = 30;            

const int SIDE_PANEL_WIDTH = 220;
const int WINDOW_WIDTH = GRID_COLS * TILE_SIZE + SIDE_PANEL_WIDTH + 100;
const int WINDOW_HEIGHT = GRID_ROWS * TILE_SIZE;

int baseDropIntervalMs = 700;       
const int LEVEL_DROP_DECREMENT = 60; 
const int MIN_DROP_INTERVAL = 100;   

const int SCORE_LINE_1 = 10;
const int SCORE_LINE_2 = 30;
const int SCORE_LINE_3 = 60;
const int SCORE_LINE_4 = 100;

const char HIGH_SCORES_FILE[] = "highscores.txt";
const int HIGH_SCORES_COUNT = 10;

const int BUTTON_SIZE = 44;
const int BUTTON_PADDING = 10;

const char FONT_PATH[] = "assets/OpenSans-Regular.ttf";

enum ScreenState { SCREEN_WELCOME, SCREEN_MENU, SCREEN_INSTRUCTIONS, SCREEN_GAME, SCREEN_HIGHSCORES, SCREEN_PAUSE };
ScreenState state = SCREEN_WELCOME;

int grid[GRID_ROWS][GRID_COLS];

sf::Color blockColors[8];

int currentType = 0;     
int currentRotation = 0; 
int currentRow = 0;      
int currentCol = 3;      

int nextType = 0;

int score = 0;
int linesCleared = 0;
int levelNum = 1;

sf::Clock dropClock;
int dropIntervalMs = baseDropIntervalMs;

int gameOverFlag = 0;

int pausedFlag = 0;

int highscores[HIGH_SCORES_COUNT];

sf::Font gameFont;

int mouseWasDown = 0;

int pieces[7][4][16] = {
    {
        {0,0,0,0,
         1,1,1,1,
         0,0,0,0,
         0,0,0,0},
         {0,0,1,0,
          0,0,1,0,
          0,0,1,0,
          0,0,1,0},
          {0,0,0,0,
           1,1,1,1,
           0,0,0,0,
           0,0,0,0},
           {0,0,1,0,
            0,0,1,0,
            0,0,1,0,
            0,0,1,0}
       },
    {
        {0,0,0,0,
         0,1,1,0,
         0,1,1,0,
         0,0,0,0},
        {0,0,0,0,
         0,1,1,0,
         0,1,1,0,
         0,0,0,0},
        {0,0,0,0,
         0,1,1,0,
         0,1,1,0,
         0,0,0,0},
        {0,0,0,0,
         0,1,1,0,
         0,1,1,0,
         0,0,0,0}
    },
    {
        {0,0,0,0,
         1,1,1,0,
         0,1,0,0,
         0,0,0,0},
        {0,0,1,0,
         0,1,1,0,
         0,0,1,0,
         0,0,0,0},
        {0,0,0,0,
         0,1,0,0,
         1,1,1,0,
         0,0,0,0},
        {0,1,0,0,
         0,1,1,0,
         0,1,0,0,
         0,0,0,0}
    },
    {
        {0,0,0,0,
         1,1,1,0,
         0,0,1,0,
         0,0,0,0},
        {0,0,1,0,
         0,0,1,0,
         0,1,1,0,
         0,0,0,0},
        {0,0,0,0,
         1,0,0,0,
         1,1,1,0,
         0,0,0,0},
        {0,1,1,0,
         0,1,0,0,
         0,1,0,0,
         0,0,0,0}
    },
    {
        {0,0,0,0,
         1,1,1,0,
         1,0,0,0,
         0,0,0,0},
        {0,1,1,0,
         0,0,1,0,
         0,0,1,0,
         0,0,0,0},
        {0,0,0,0,
         0,0,1,0,
         1,1,1,0,
         0,0,0,0},
        {0,1,0,0,
         0,1,0,0,
         0,1,1,0,
         0,0,0,0}
    },
    {
        {0,0,0,0,
         0,1,1,0,
         1,1,0,0,
         0,0,0,0},
        {0,1,0,0,
         0,1,1,0,
         0,0,1,0,
         0,0,0,0},
        {0,0,0,0,
         0,1,1,0,
         1,1,0,0,
         0,0,0,0},
        {0,1,0,0,
         0,1,1,0,
         0,0,1,0,
         0,0,0,0}
    },
    {
        {0,0,0,0,
         1,1,0,0,
         0,1,1,0,
         0,0,0,0},
        {0,0,1,0,
         0,1,1,0,
         0,1,0,0,
         0,0,0,0},
        {0,0,0,0,
         1,1,0,0,
         0,1,1,0,
         0,0,0,0},
        {0,0,1,0,
         0,1,1,0,
         0,1,0,0,
         0,0,0,0}
    }
};

void clearGrid() {
    for (int r = 0; r < GRID_ROWS; ++r)
        for (int c = 0; c < GRID_COLS; ++c)
            grid[r][c] = 0;
}

int insideGrid(int r, int c) {
    return (r >= 0 && r < GRID_ROWS && c >= 0 && c < GRID_COLS) ? 1 : 0;
}

int checkCollision(int pType, int rotation, int testRow, int testCol) {
    int* shape = (int*)pieces[pType][rotation]; 
    for (int pr = 0; pr < 4; ++pr) {
        for (int pc = 0; pc < 4; ++pc) {
            int val = shape[pr * 4 + pc];
            if (val == 0) continue;
            int gr = testRow + pr;
            int gc = testCol + pc;
            if (!insideGrid(gr, gc)) return 1;      
            if (grid[gr][gc] != 0) return 1;       
        }
    }
    return 0; 
}

void lockPiece() {
    int* shape = (int*)pieces[currentType][currentRotation];
    for (int pr = 0; pr < 4; ++pr) {
        for (int pc = 0; pc < 4; ++pc) {
            if (shape[pr * 4 + pc]) {
                int gr = currentRow + pr;
                int gc = currentCol + pc;
                if (insideGrid(gr, gc)) grid[gr][gc] = currentType + 1; 
            }
        }
    }
}

int clearFullLines() {
    int lines = 0;
    for (int r = GRID_ROWS - 1; r >= 0; --r) {
        int full = 1;
        for (int c = 0; c < GRID_COLS; ++c) {
            if (grid[r][c] == 0) { full = 0; break; }
        }
        if (full) {
            for (int rr = r; rr > 0; --rr)
                for (int cc = 0; cc < GRID_COLS; ++cc)
                    grid[rr][cc] = grid[rr - 1][cc];
            for (int cc = 0; cc < GRID_COLS; ++cc) grid[0][cc] = 0;
            ++lines;
            ++r; 
        }
    }
    return lines;
}

void spawnPiece() {
    currentType = nextType;
    nextType = rand() % 7;
    currentRotation = 0;
    currentRow = 0;
    currentCol = 3; 
    if (checkCollision(currentType, currentRotation, currentRow, currentCol)) {
        gameOverFlag = 1;
    }
}

void drawTile(sf::RenderWindow& win, int r, int c, int colorId, bool ghost) {
    sf::RectangleShape rect(sf::Vector2f((float)TILE_SIZE - 2.0f, (float)TILE_SIZE - 2.0f));
    rect.setPosition((float)c * TILE_SIZE + 1.0f, (float)r * TILE_SIZE + 1.0f);
    sf::Color col = blockColors[colorId];
    if (ghost) {
        col.a = 80;
    }
    rect.setFillColor(col);
    rect.setOutlineColor(sf::Color(40, 40, 40));
    rect.setOutlineThickness(1.0f);
    win.draw(rect);
}

int computeGhostRow() {
    int testRow = currentRow;
    while (!checkCollision(currentType, currentRotation, testRow + 1, currentCol)) {
        testRow++;
        if (testRow > GRID_ROWS) break;
    }
    return testRow;
}

void drawGameScreen(sf::RenderWindow& win) {
    sf::RectangleShape bg(sf::Vector2f((float)GRID_COLS * TILE_SIZE, (float)GRID_ROWS * TILE_SIZE));
    bg.setPosition(0, 0);
    bg.setFillColor(sf::Color(20, 20, 20));
    win.draw(bg);

    for (int r = 0; r < GRID_ROWS; ++r)
        for (int c = 0; c < GRID_COLS; ++c)
            if (grid[r][c] != 0)
                drawTile(win, r, c, grid[r][c], 0);

    int ghostRow = computeGhostRow();
    int* shape = (int*)pieces[currentType][currentRotation];
    for (int pr = 0; pr < 4; ++pr)
        for (int pc = 0; pc < 4; ++pc)
            if (shape[pr * 4 + pc]) {
                int gr = ghostRow + pr;
                int gc = currentCol + pc;
                if (insideGrid(gr, gc))
                    drawTile(win, gr, gc, currentType + 1, 1); 
            }

    for (int pr = 0; pr < 4; ++pr)
        for (int pc = 0; pc < 4; ++pc)
            if (shape[pr * 4 + pc]) {
                int gr = currentRow + pr;
                int gc = currentCol + pc;
                if (insideGrid(gr, gc))
                    drawTile(win, gr, gc, currentType + 1, 0);
            }

    sf::RectangleShape line;
    line.setFillColor(sf::Color(40, 40, 40));
    for (int c = 0; c <= GRID_COLS; ++c) {
        line.setSize(sf::Vector2f(1.0f, (float)GRID_ROWS * TILE_SIZE));
        line.setPosition((float)c * TILE_SIZE, 0);
        win.draw(line);
    }
    for (int r = 0; r <= GRID_ROWS; ++r) {
        line.setSize(sf::Vector2f((float)GRID_COLS * TILE_SIZE, 1.0f));
        line.setPosition(0, (float)r * TILE_SIZE);
        win.draw(line);
    }

    sf::RectangleShape panel(sf::Vector2f((float)SIDE_PANEL_WIDTH, (float)WINDOW_HEIGHT));
    panel.setPosition((float)GRID_COLS * TILE_SIZE, 0);
    panel.setFillColor(sf::Color(18, 18, 18));
    win.draw(panel);

    sf::Text t;
    t.setFont(gameFont);
    t.setCharacterSize(18);
    t.setFillColor(sf::Color::White);

    t.setString("Score:");
    t.setPosition((float)GRID_COLS * TILE_SIZE + 12.0f, 12.0f);
    win.draw(t);
    t.setString(std::to_string(score));
    t.setPosition((float)GRID_COLS * TILE_SIZE + 12.0f, 34.0f);
    win.draw(t);

    t.setString("Lines:");
    t.setPosition((float)GRID_COLS * TILE_SIZE + 12.0f, 70.0f);
    win.draw(t);
    t.setString(std::to_string(linesCleared));
    t.setPosition((float)GRID_COLS * TILE_SIZE + 12.0f, 92.0f);
    win.draw(t);

    t.setString("Level:");
    t.setPosition((float)GRID_COLS * TILE_SIZE + 12.0f, 128.0f);
    win.draw(t);
    t.setString(std::to_string(levelNum));
    t.setPosition((float)GRID_COLS * TILE_SIZE + 12.0f, 150.0f);
    win.draw(t);

    t.setString("Next:");
    t.setPosition((float)GRID_COLS * TILE_SIZE + 12.0f, 190.0f);
    win.draw(t);

    int* nshape = (int*)pieces[nextType][0];
    float px = (float)GRID_COLS * TILE_SIZE + 12.0f;
    float py = 220.0f;
    for (int pr = 0; pr < 4; ++pr) {
        for (int pc = 0; pc < 4; ++pc) {
            if (nshape[pr * 4 + pc]) {
                sf::RectangleShape rshape(sf::Vector2f((float)TILE_SIZE / 2 - 2.0f, (float)TILE_SIZE / 2 - 2.0f));
                rshape.setPosition(px + pc * (TILE_SIZE / 2), py + pr * (TILE_SIZE / 2));
                rshape.setFillColor(blockColors[nextType + 1]);
                rshape.setOutlineColor(sf::Color(40, 40, 40));
                rshape.setOutlineThickness(1.0f);
                win.draw(rshape);
            }
        }
    }

    float bx = (float)GRID_COLS * TILE_SIZE + 12.0f;
    float by = 360.0f;

    sf::RectangleShape btn;
    btn.setSize(sf::Vector2f((float)BUTTON_SIZE, (float)BUTTON_SIZE));
    btn.setOutlineThickness(2.0f);
    btn.setOutlineColor(sf::Color::White);

    btn.setPosition(bx, by);
    btn.setFillColor(sf::Color(30, 30, 30));
    win.draw(btn);
    t.setString("L");
    t.setCharacterSize(20);
    t.setPosition(bx + 14, by + 8);
    win.draw(t);

    btn.setPosition(bx + BUTTON_SIZE + BUTTON_PADDING, by);
    win.draw(btn);
    t.setString("R");
    t.setPosition(bx + BUTTON_SIZE + BUTTON_PADDING + 14, by + 8);
    win.draw(t);

    btn.setPosition(bx + (BUTTON_SIZE + BUTTON_PADDING) * 2, by);
    win.draw(btn);
    t.setString("D");
    t.setPosition(bx + (BUTTON_SIZE + BUTTON_PADDING) * 2 + 14, by + 8);
    win.draw(t);

    btn.setPosition(bx, by + BUTTON_SIZE + BUTTON_PADDING);
    win.draw(btn);
    t.setString("CW");
    t.setCharacterSize(16);
    t.setPosition(bx + 8, by + BUTTON_SIZE + BUTTON_PADDING + 10);
    win.draw(t);

    btn.setPosition(bx + BUTTON_SIZE + BUTTON_PADDING, by + BUTTON_SIZE + BUTTON_PADDING);
    win.draw(btn);
    t.setString("CCW");
    t.setPosition(bx + BUTTON_SIZE + BUTTON_PADDING + 4, by + BUTTON_SIZE + BUTTON_PADDING + 10);
    win.draw(t);

    t.setCharacterSize(14);
    t.setString("Press P to Pause");
    t.setPosition(bx, WINDOW_HEIGHT - 40);
    win.draw(t);
}

void readHighScores() {
    for (int i = 0; i < HIGH_SCORES_COUNT; ++i) highscores[i] = 0;

    FILE* f = fopen(HIGH_SCORES_FILE, "r");
    if (!f) return;
    for (int i = 0; i < HIGH_SCORES_COUNT; ++i) {
        int v;
        if (fscanf(f, "%d", &v) == 1) highscores[i] = v;
        else break;
    }
    fclose(f);
}

void writeHighScores() {
    FILE* f = fopen(HIGH_SCORES_FILE, "w");
    if (!f) return;
    for (int i = 0; i < HIGH_SCORES_COUNT; ++i) {
        fprintf(f, "%d\n", highscores[i]);
    }
    fclose(f);
}

void insertHighScore(int sc) {
    int pos = -1;
    for (int i = 0; i < HIGH_SCORES_COUNT; ++i) {
        if (sc > highscores[i]) { pos = i; break; }
    }
    if (pos == -1) return; 
    for (int i = HIGH_SCORES_COUNT - 1; i > pos; --i) highscores[i] = highscores[i - 1];
    highscores[pos] = sc;
    writeHighScores();
}

void initColors() {
    blockColors[0] = sf::Color::Black;
    blockColors[1] = sf::Color(0, 255, 255);  
    blockColors[2] = sf::Color(255, 200, 0);  
    blockColors[3] = sf::Color(160, 32, 240); 
    blockColors[4] = sf::Color(0, 0, 255);    
    blockColors[5] = sf::Color(255, 165, 0);  
    blockColors[6] = sf::Color(0, 200, 0);    
    blockColors[7] = sf::Color(220, 20, 60);  
}

void startNewGame() {
    clearGrid();
    score = 0;
    linesCleared = 0;
    levelNum = 1;
    dropIntervalMs = baseDropIntervalMs;
    gameOverFlag = 0;
    pausedFlag = 0;
    nextType = rand() % 7;
    spawnPiece();
    dropClock.restart();
}

void updateLevelByTimeOrLines() {
    int newLevel = 1 + linesCleared / 10;
    if (newLevel < 1) newLevel = 1;
    levelNum = newLevel;
    dropIntervalMs = baseDropIntervalMs - (levelNum - 1) * LEVEL_DROP_DECREMENT;
    if (dropIntervalMs < MIN_DROP_INTERVAL) dropIntervalMs = MIN_DROP_INTERVAL;
}

void moveLeft() {
    if (!checkCollision(currentType, currentRotation, currentRow, currentCol - 1)) currentCol -= 1;
}

void moveRight() {
    if (!checkCollision(currentType, currentRotation, currentRow, currentCol + 1)) currentCol += 1;
}

int softDrop() {
    if (!checkCollision(currentType, currentRotation, currentRow + 1, currentCol)) {
        currentRow += 1;
        return 0;
    }
    else {
        lockPiece();
        int lines = clearFullLines();
        if (lines > 0) {
            int add = 0;
            if (lines == 1) add = SCORE_LINE_1 * levelNum;
            else if (lines == 2) add = SCORE_LINE_2 * levelNum;
            else if (lines == 3) add = SCORE_LINE_3 * levelNum;
            else if (lines == 4) add = SCORE_LINE_4 * levelNum;
            score += add;
            linesCleared += lines;
        }
        spawnPiece();
        return 1;
    }
}

void hardDrop() {
    int ghost = computeGhostRow();
    currentRow = ghost;
    lockPiece();
    int lines = clearFullLines();
    if (lines > 0) {
        int add = 0;
        if (lines == 1) add = SCORE_LINE_1 * levelNum;
        else if (lines == 2) add = SCORE_LINE_2 * levelNum;
        else if (lines == 3) add = SCORE_LINE_3 * levelNum;
        else if (lines == 4) add = SCORE_LINE_4 * levelNum;
        score += add;
        linesCleared += lines;
    }
    spawnPiece();
}

void rotateCW() {
    int newRot = (currentRotation + 1) % 4;
    if (!checkCollision(currentType, newRot, currentRow, currentCol)) {
        currentRotation = newRot;
    }
    else {
        if (!checkCollision(currentType, newRot, currentRow, currentCol - 1)) {
            currentCol -= 1;
            currentRotation = newRot;
        }
        else if (!checkCollision(currentType, newRot, currentRow, currentCol + 1)) {
            currentCol += 1;
            currentRotation = newRot;
        }
    }
}

void rotateCCW() {
    int newRot = (currentRotation + 3) % 4;
    if (!checkCollision(currentType, newRot, currentRow, currentCol)) {
        currentRotation = newRot;
    }
    else {
        if (!checkCollision(currentType, newRot, currentRow, currentCol - 1)) {
            currentCol -= 1;
            currentRotation = newRot;
        }
        else if (!checkCollision(currentType, newRot, currentRow, currentCol + 1)) {
            currentCol += 1;
            currentRotation = newRot;
        }
    }
}

void drawWelcome(sf::RenderWindow& win) {
    win.clear(sf::Color(12, 12, 12));
    sf::Text t;
    t.setFont(gameFont);
    t.setCharacterSize(40);
    t.setFillColor(sf::Color::White);
    t.setString("TETRIS - BSDSev");
    t.setPosition(40, 40);
    win.draw(t);

    t.setCharacterSize(20);
    t.setString("1. Start Game");
    t.setPosition(60, 140);
    win.draw(t);
    t.setString("2. Instructions");
    t.setPosition(60, 180);
    win.draw(t);
    t.setString("3. High Scores");
    t.setPosition(60, 220);
    win.draw(t);
    t.setString("4. Exit");
    t.setPosition(60, 260);
    win.draw(t);

    t.setCharacterSize(14);
    t.setString("Controls: Arrow keys for movement, Up/Down rotate, Space hard-drop, P pause");
    t.setPosition(40, WINDOW_HEIGHT - 40);
    win.draw(t);
}

void drawInstructions(sf::RenderWindow& win) {
    win.clear(sf::Color(8, 8, 8));
    sf::Text t;
    t.setFont(gameFont);
    t.setCharacterSize(20);
    t.setFillColor(sf::Color::White);
    t.setString("Instructions");
    t.setPosition(40, 24);
    win.draw(t);

    t.setCharacterSize(16);
    t.setPosition(40, 80);
    t.setString("- Fill horizontal lines with blocks to clear them.\n- Use Left/Right arrows to move piece.\n- Use Up arrow to rotate clockwise.\n- Use Z to rotate counter-clockwise.\n- Down arrow to soften drop, Space for hard drop.\n- On-screen buttons also work with mouse.\n- Press P to pause during the game.");
    win.draw(t);

    t.setCharacterSize(14);
    t.setString("Press B to go back to main menu.");
    t.setPosition(40, WINDOW_HEIGHT - 40);
    win.draw(t);
}

void drawHighScoresScreen(sf::RenderWindow& win) {
    win.clear(sf::Color(10, 10, 10));
    sf::Text t;
    t.setFont(gameFont);
    t.setCharacterSize(26);
    t.setFillColor(sf::Color::White);
    t.setString("High Scores");
    t.setPosition(40, 24);
    win.draw(t);

    t.setCharacterSize(18);
    for (int i = 0; i < HIGH_SCORES_COUNT; ++i) {
        char buf[64];
        sprintf(buf, "%2d.      %d", i + 1, highscores[i]);
        t.setString(buf);
        t.setPosition(60, 80 + i * 28);
        win.draw(t);
    }

    t.setCharacterSize(14);
    t.setString("Press B to go back.");
    t.setPosition(40, WINDOW_HEIGHT - 40);
    win.draw(t);
}

void drawPauseMenu(sf::RenderWindow& win) {
    sf::RectangleShape overlay(sf::Vector2f((float)WINDOW_WIDTH, (float)WINDOW_HEIGHT));
    overlay.setFillColor(sf::Color(0, 0, 0, 160));
    win.draw(overlay);

    sf::Text t;
    t.setFont(gameFont);
    t.setCharacterSize(30);
    t.setFillColor(sf::Color::White);
    t.setString("PAUSED");
    t.setPosition(WINDOW_WIDTH / 2 - 60, WINDOW_HEIGHT / 2 - 120);
    win.draw(t);

    t.setCharacterSize(18);
    t.setString("1. Start New Game");
    t.setPosition(WINDOW_WIDTH / 2 - 120, WINDOW_HEIGHT / 2 - 60);
    win.draw(t);
    t.setString("2. High Scores");
    t.setPosition(WINDOW_WIDTH / 2 - 120, WINDOW_HEIGHT / 2 - 30);
    win.draw(t);
    t.setString("3. Help / Instructions");
    t.setPosition(WINDOW_WIDTH / 2 - 120, WINDOW_HEIGHT / 2 + 0);
    win.draw(t);
    t.setString("4. Exit to Main Menu");
    t.setPosition(WINDOW_WIDTH / 2 - 120, WINDOW_HEIGHT / 2 + 30);
    win.draw(t);
    t.setString("5. Continue");
    t.setPosition(WINDOW_WIDTH / 2 - 120, WINDOW_HEIGHT / 2 + 60);
    win.draw(t);
}

int main() {
    srand((unsigned int)time(NULL));

    if (!gameFont.loadFromFile(FONT_PATH)) {
        std::printf("Missing font: %s\nPut a TTF font (OpenSans-Regular.ttf recommended) into assets/ and try again.\n", FONT_PATH);
        return 1;
    }

    initColors();
    readHighScores();

    sf::RenderWindow window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Tetris - Single File Procedural");
    window.setFramerateLimit(60);

    state = SCREEN_WELCOME;

    nextType = rand() % 7;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::KeyPressed) {
                if (state == SCREEN_WELCOME) {
                    if (event.key.code == sf::Keyboard::Num1 || event.key.code == sf::Keyboard::Enter) {
                        startNewGame();
                        state = SCREEN_GAME;
                    }
                    else if (event.key.code == sf::Keyboard::Num2) {
                        state = SCREEN_INSTRUCTIONS;
                    }
                    else if (event.key.code == sf::Keyboard::Num3) {
                        readHighScores();
                        state = SCREEN_HIGHSCORES;
                    }
                    else if (event.key.code == sf::Keyboard::Num4 || event.key.code == sf::Keyboard::Escape) {
                        window.close();
                    }
                }
                else if (state == SCREEN_INSTRUCTIONS || state == SCREEN_HIGHSCORES) {
                    if (event.key.code == sf::Keyboard::B) {
                        state = SCREEN_WELCOME;
                    }
                }
                else if (state == SCREEN_GAME) {
                    if (!gameOverFlag && !pausedFlag) {
                        if (event.key.code == sf::Keyboard::Left) moveLeft();
                        if (event.key.code == sf::Keyboard::Right) moveRight();
                        if (event.key.code == sf::Keyboard::Down) softDrop();
                        if (event.key.code == sf::Keyboard::Up) rotateCW();
                        if (event.key.code == sf::Keyboard::Z) rotateCCW();
                        if (event.key.code == sf::Keyboard::Space) hardDrop();
                    }
                    if (event.key.code == sf::Keyboard::P) {
                        pausedFlag = !pausedFlag;
                        if (pausedFlag) state = SCREEN_PAUSE;
                        else state = SCREEN_GAME;
                    }
                }
                else if (state == SCREEN_PAUSE) {
                    if (event.key.code == sf::Keyboard::Num1) {
                        startNewGame();
                        state = SCREEN_GAME;
                    }
                    else if (event.key.code == sf::Keyboard::Num2) {
                        readHighScores();
                        state = SCREEN_HIGHSCORES;
                    }
                    else if (event.key.code == sf::Keyboard::Num3) {
                        state = SCREEN_INSTRUCTIONS;
                    }
                    else if (event.key.code == sf::Keyboard::Num4) {
                        state = SCREEN_WELCOME;
                    }
                    else if (event.key.code == sf::Keyboard::Num5 || event.key.code == sf::Keyboard::P) {
                        pausedFlag = 0;
                        state = SCREEN_GAME;
                    }
                }
            }

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                int mx = event.mouseButton.x;
                int my = event.mouseButton.y;

                if (state == SCREEN_WELCOME) {
                }
                else if (state == SCREEN_GAME) {
                    float bx = (float)GRID_COLS * TILE_SIZE + 12.0f;
                    float by = 360.0f;
                    sf::IntRect leftRect((int)bx, (int)by, BUTTON_SIZE, BUTTON_SIZE);
                    sf::IntRect rightRect((int)(bx + BUTTON_SIZE + BUTTON_PADDING), (int)by, BUTTON_SIZE, BUTTON_SIZE);
                    sf::IntRect downRect((int)(bx + 2 * (BUTTON_SIZE + BUTTON_PADDING)), (int)by, BUTTON_SIZE, BUTTON_SIZE);
                    sf::IntRect cwRect((int)bx, (int)(by + BUTTON_SIZE + BUTTON_PADDING), BUTTON_SIZE, BUTTON_SIZE);
                    sf::IntRect ccwRect((int)(bx + BUTTON_SIZE + BUTTON_PADDING), (int)(by + BUTTON_SIZE + BUTTON_PADDING), BUTTON_SIZE, BUTTON_SIZE);

                    if (leftRect.contains(mx, my)) moveLeft();
                    if (rightRect.contains(mx, my)) moveRight();
                    if (downRect.contains(mx, my)) softDrop();
                    if (cwRect.contains(mx, my)) rotateCW();
                    if (ccwRect.contains(mx, my)) rotateCCW();
                }
                else if (state == SCREEN_HIGHSCORES) {
                    state = SCREEN_WELCOME;
                }
                else if (state == SCREEN_INSTRUCTIONS) {
                    state = SCREEN_WELCOME;
                }
                else if (state == SCREEN_PAUSE) {
                    pausedFlag = 0;
                    state = SCREEN_GAME;
                }
            }
        } 

        if (state == SCREEN_GAME && !pausedFlag && !gameOverFlag) {
            
            if (dropClock.getElapsedTime().asMilliseconds() >= dropIntervalMs) {
                softDrop();
                dropClock.restart();
            }
            updateLevelByTimeOrLines();
        }

        if (gameOverFlag) {
            
            insertHighScore(score);
            
            pausedFlag = 1;
            state = SCREEN_PAUSE;
            gameOverFlag = 0; 
        }

        if (state == SCREEN_WELCOME) {
            drawWelcome(window);
        }
        else if (state == SCREEN_INSTRUCTIONS) {
            drawInstructions(window);
        }
        else if (state == SCREEN_HIGHSCORES) {
            drawHighScoresScreen(window);
        }
        else if (state == SCREEN_GAME) {
            window.clear(sf::Color::Black);
            drawGameScreen(window);
        }
        else if (state == SCREEN_PAUSE) {
            
            window.clear(sf::Color::Black);
            drawGameScreen(window);
            drawPauseMenu(window);
        }

        window.display();
    } 
    return 0;
}


