#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <conio.h>  // For getch()
#include <windows.h> // For system("cls")

using namespace std;

#define WIDTH 40
#define HEIGHT 20
#define PACMAN 'C'
#define WALL '#'
#define FOOD '.'
#define EMPTY ' '
#define DEMON 'X'

class PacmanGame {
private:
    vector<vector<char>> board;
    int score = 0;
    int food = 0;
    int curr = 0;
    int pacman_x, pacman_y;
    int result = 0; // 0: Playing, 1: Lost, 2: Won

public:
    PacmanGame() {
        board.resize(HEIGHT, vector<char>(WIDTH, EMPTY));
        srand(time(0));
        initialize();
    }

    void initialize() {
        // Draw boundaries
        for (int i = 0; i < HEIGHT; ++i) {
            for (int j = 0; j < WIDTH; ++j) {
                if (i == 0 || j == 0 || i == HEIGHT - 1 || j == WIDTH - 1)
                    board[i][j] = WALL;
            }
        }

        // Random inner walls
        int count = 50;
        while (count--) {
            int i = rand() % HEIGHT;
            int j = rand() % WIDTH;
            if (board[i][j] == EMPTY)
                board[i][j] = WALL;
        }

        // Random horizontal walls
        for (int k = 0; k < 5; ++k) {
            int row = rand() % HEIGHT;
            for (int j = 3; j < WIDTH - 3; ++j) {
                if (board[row][j] == EMPTY)
                    board[row][j] = WALL;
            }
        }

        // Random demons
        count = 10;
        while (count--) {
            int i = rand() % HEIGHT;
            int j = rand() % WIDTH;
            if (board[i][j] == EMPTY)
                board[i][j] = DEMON;
        }

        // Set pacman at center
        pacman_x = WIDTH / 2;
        pacman_y = HEIGHT / 2;
        board[pacman_y][pacman_x] = PACMAN;

        // Place food
        for (int i = 0; i < HEIGHT; ++i) {
            for (int j = 0; j < WIDTH; ++j) {
                if (i % 2 == 0 && j % 2 == 0 &&
                    board[i][j] == EMPTY) {
                    board[i][j] = FOOD;
                    ++food;
                }
            }
        }

        food -= 35; // adjust as in C code
    }

    void draw() {
        system("cls"); // clear screen
        for (const auto& row : board) {
            for (char cell : row) {
                cout << cell;
            }
            cout << "\n";
        }
        cout << "Score: " << score << "\n";
    }

    void move(int dx, int dy) {
        int new_x = pacman_x + dx;
        int new_y = pacman_y + dy;

        if (board[new_y][new_x] == WALL)
            return;

        if (board[new_y][new_x] == FOOD) {
            ++score;
            ++curr;
            --food;
            if (food == 0) {
                result = 2; // win
                return;
            }
        } else if (board[new_y][new_x] == DEMON) {
            result = 1; // lose
            return;
        }

        board[pacman_y][pacman_x] = EMPTY;
        pacman_x = new_x;
        pacman_y = new_y;
        board[pacman_y][pacman_x] = PACMAN;
    }

    void play() {
        char ch;
        int totalFood = food;

        cout << "Use keys: W (up), A (left), D (right), S (down)\n";
        cout << "Press Q to quit\n";
        cout << "Enter Y to continue: ";

        ch = getch();
        if (ch != 'y' && ch != 'Y') {
            cout << "Exit Game!\n";
            return;
        }

        while (true) {
            draw();
            cout << "Total Food Count: " << totalFood << "\n";
            cout << "Total Food Eaten: " << curr << "\n";

            if (result == 1) {
                system("cls");
                cout << "Game Over! Caught by Demon.\n";
                cout << "Your Score: " << score << "\n";
                break;
            }

            if (result == 2) {
                system("cls");
                cout << "You Win!\n";
                cout << "Your Score: " << score << "\n";
                break;
            }

            ch = getch();

            switch (ch) {
                case 'w': move(0, -1); break;
                case 's': move(0, 1); break;
                case 'a': move(-1, 0); break;
                case 'd': move(1, 0); break;
                case 'q':
                    cout << "Game Over! Your Score: " << score << "\n";
                    return;
            }
        }
    }
};

int main() {
    PacmanGame game;
    game.play();
    return 0;
}
