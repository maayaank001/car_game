#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#define WIDTH 20
#define HEIGHT 10

int carX, carY;        // Player car position
int obsX, obsY;        // Obstacle position
int score;
int gameOver;

void setup();
void draw();
void input();
void logic();

int main() {
    setup();

    while (!gameOver) {
        draw();
        input();
        logic();
        Sleep(150); // control speed
    }

    printf("\n💥 Crash! Game Over 💥\n");
    printf("Final Score: %d\n", score);
    return 0;
}

void setup() {
    carX = WIDTH / 2;
    carY = HEIGHT - 1;
    obsX = rand() % WIDTH;
    obsY = 0;
    score = 0;
    gameOver = 0;
    srand(time(0));
}

void draw() {
    system("cls");

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == carY && j == carX)
                printf("A");  // Car (player)
            else if (i == obsY && j == obsX)
                printf("X");  // Obstacle
            else
                printf(" ");
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
    printf("Use ← (a) and → (d) to move, 'x' to exit\n");
}

void input() {
    if (_kbhit()) {
        switch (_getch()) {
        case 'a':
            if (carX > 0) carX--;
            break;
        case 'd':
            if (carX < WIDTH - 1) carX++;
            break;
        case 'x':
            gameOver = 1;
            break;
        }
    }
}

void logic() {
    obsY++;

    if (obsY >= HEIGHT) {
        obsY = 0;
        obsX = rand() % WIDTH;
        score++;
    }

    // Collision check
    if (carX == obsX && carY == obsY) {
        gameOver = 1;
    }
}
