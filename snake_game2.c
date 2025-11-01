#include <stdio.h>
#include <stdlib.h>
#include <conio.h>   // For _kbhit() and _getch() on Windows
#include <windows.h> // For Sleep(), gotoxy(), and cursor hiding

// Define game parameters
#define WIDTH 40
#define HEIGHT 20

// Global variables for game state
int gameover;
int score;
int snakeX, snakeY; // Snake head coordinates
int fruitX, fruitY; // Fruit coordinates
int snakeTailX[100], snakeTailY[100]; // Snake body coordinates
int snakeTailLen;
enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
enum eDirection dir;

// Function to move cursor (avoid flickering)
void gotoxy(int x, int y) {
    COORD pos = {x, y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

// Function to hide cursor
void HideCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

void Setup() {
    gameover = 0;
    dir = STOP;
    snakeX = WIDTH / 2;
    snakeY = HEIGHT / 2;
    fruitX = rand() % WIDTH;
    fruitY = rand() % HEIGHT;
    score = 0;
    snakeTailLen = 0;
}

void Draw() {
    gotoxy(0, 0); // Move cursor to top-left instead of clearing screen

    // Draw top border
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");

    // Draw game area
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH + 2; j++) {
            if (j == 0 || j == WIDTH + 1) printf("#"); // Side borders
            else if (i == snakeY && j == snakeX + 1) printf("O"); // Snake head
            else if (i == fruitY && j == fruitX + 1) printf("F"); // Fruit
            else {
                int printTail = 0;
                for (int k = 0; k < snakeTailLen; k++) {
                    if (snakeTailX[k] == j - 1 && snakeTailY[k] == i) {
                        printf("o"); // Snake body
                        printTail = 1;
                        break;
                    }
                }
                if (!printTail) printf(" "); // Empty space
            }
        }
        printf("\n");
    }

    // Draw bottom border
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");
    printf("Score: %d\n", score);
    printf("Press 'x' to quit.\n");
}

void Input() {
    if (_kbhit()) { // Check for keyboard input
        switch (_getch()) { // Get character without waiting for Enter
            case 'a': if (dir != RIGHT) dir = LEFT; break;
            case 'd': if (dir != LEFT) dir = RIGHT; break;
            case 'w': if (dir != DOWN) dir = UP; break;
            case 's': if (dir != UP) dir = DOWN; break;
            case 'x': gameover = 1; break;
        }
    }
}

void Logic() {
    int prevX = snakeTailX[0];
    int prevY = snakeTailY[0];
    int prev2X, prev2Y;
    snakeTailX[0] = snakeX;
    snakeTailY[0] = snakeY;

    for (int i = 1; i < snakeTailLen; i++) {
        prev2X = snakeTailX[i];
        prev2Y = snakeTailY[i];
        snakeTailX[i] = prevX;
        snakeTailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    switch (dir) {
        case LEFT: snakeX--; break;
        case RIGHT: snakeX++; break;
        case UP: snakeY--; break;
        case DOWN: snakeY++; break;
        default: break;
    }

    // Check for wall collision
    if (snakeX < 0 || snakeX >= WIDTH || snakeY < 0 || snakeY >= HEIGHT) {
        gameover = 1;
    }

    // Check for self-collision
    for (int i = 0; i < snakeTailLen; i++) {
        if (snakeTailX[i] == snakeX && snakeTailY[i] == snakeY) {
            gameover = 1;
        }
    }

    // Check for fruit consumption
    if (snakeX == fruitX && snakeY == fruitY) {
        score += 10;
        fruitX = rand() % WIDTH;
        fruitY = rand() % HEIGHT;
        snakeTailLen++;
    }
}

int main() {
    Setup();
    HideCursor(); // Hide cursor at start

    while (!gameover) {
        Draw();
        Input();
        Logic();
        Sleep(100); // Control game speed (Windows specific)
    }
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}
