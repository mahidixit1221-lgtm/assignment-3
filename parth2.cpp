#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20

#define PLAYER '^'
#define OBSTACLE 'O'
#define BULLET '|'
#define EMPTY ' '

int score = 0;
int highScore = 0;

int playerX = WIDTH / 2;

int gameRunning = 1;

int obstacleCount = 0;
int bulletCount = 0;

typedef struct {
    int x, y;
} Point;

Point obstacles[200];
Point bullets[200];

HANDLE hConsole;

// Move cursor without clearing screen (smooth animation)
void gotoXY(int x, int y) {
    COORD pos = {x, y};
    SetConsoleCursorPosition(hConsole, pos);
}

// Hide blinking cursor
void hideCursor() {
    CONSOLE_CURSOR_INFO info = {1, FALSE};
    SetConsoleCursorInfo(hConsole, &info);
}

void draw() {
    gotoXY(0, 0);

    printf("Score: %d | High Score: %d\n", score, highScore);
    for (int i = 0; i < WIDTH + 2; i++) printf("-");
    printf("\n");

    for (int y = 0; y < HEIGHT; y++) {
        printf("|");
        for (int x = 0; x < WIDTH; x++) {
            int drawn = 0;

            // Player
            if (y == HEIGHT - 1 && x == playerX) {
                printf("%c", PLAYER);
                drawn = 1;
            }

            // Bullets
            for (int b = 0; b < bulletCount; b++) {
                if (bullets[b].x == x && bullets[b].y == y) {
                    printf("%c", BULLET);
                    drawn = 1;
                    break;
                }
            }

            // Obstacles
            for (int o = 0; o < obstacleCount; o++) {
                if (obstacles[o].x == x && obstacles[o].y == y) {
                    printf("%c", OBSTACLE);
                    drawn = 1;
                    break;
                }
            }

            if (!drawn) printf("%c", EMPTY);
        }
        printf("|\n");
    }

    for (int i = 0; i < WIDTH + 2; i++) printf("-");
    printf("\n");
}

void update() {
    // Move bullets up
    for (int i = 0; i < bulletCount; i++) {
        bullets[i].y--;
        if (bullets[i].y < 0) {
            bullets[i] = bullets[bulletCount - 1];
            bulletCount--;
        }
    }

    // Move obstacles down
    for (int i = 0; i < obstacleCount; i++) {
        obstacles[i].y++;

        if (obstacles[i].y >= HEIGHT) {
            obstacles[i] = obstacles[obstacleCount - 1];
            obstacleCount--;
            score -= 10;
            if (score < 0) score = 0;
        }
    }

    // Bullet hits obstacle
    for (int b = 0; b < bulletCount; b++) {
        for (int o = 0; o < obstacleCount; o++) {
            if (bullets[b].x == obstacles[o].x &&
                bullets[b].y == obstacles[o].y) {

                score += 20;

                // remove bullet
                bullets[b] = bullets[bulletCount - 1];
                bulletCount--;

                // remove obstacle
                obstacles[o] = obstacles[obstacleCount - 1];
                obstacleCount--;
                break;
            }
        }
    }

    // Player collision
    for (int o = 0; o < obstacleCount; o++) {
        if (obstacles[o].x == playerX && obstacles[o].y == HEIGHT - 1) {
            gameRunning = 0;
            return;
        }
    }

    // Spawn new obstacle
    if (rand() % 10 == 0) {
        obstacles[obstacleCount].x = rand() % WIDTH;
        obstacles[obstacleCount].y = 0;
        obstacleCount++;
    }

    // Update high score
    if (score > highScore)
        highScore = score;
}

void input() {
    if (_kbhit()) {
        int key = _getch();

        // Arrow keys send 2 characters
        if (key == 224) {
            key = _getch();

            if (key == 75 && playerX > 0) playerX--;        // LEFT ARROW
            if (key == 77 && playerX < WIDTH - 1) playerX++; // RIGHT ARROW
        }

        if (key == ' ') {
            bullets[bulletCount].x = playerX;
            bullets[bulletCount].y = HEIGHT - 2;
            bulletCount++;
        }

        if (key == 'q') gameRunning = 0;
    }
}

int main() {
    srand(time(NULL));

    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    hideCursor();

    while (gameRunning) {
        input();
        update();
        draw();
        Sleep(50);  // Smooth & fast animation
    }

    gotoXY(0, HEIGHT + 3);
    printf("GAME OVER! Final Score: %d\n", score);

    return 0;
}
