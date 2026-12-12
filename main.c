#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <ncurses.h>

void DisplayField(int n, int m, char field[n][m]) {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            printf("%c", field[i][j]);
        }
        printf("%c", '\n');
    }
}

enum Direction {
    UP = 119, RIGHT = 100, DOWN = 115, LEFT = 97, INVALID
};

enum Direction GetDirection(char input) {
    switch (input) {
        case 'w':
            return UP;
        case 'd':
            return RIGHT;
        case 's':
            return DOWN;
        case 'a':
            return LEFT;
        default:
            return INVALID;
    }
}

int main() {
    int n = 8;
    int m = 16;
    // char field[n][m];

    // for (int i = 0; i < n; ++i) {
    //     field[i][0] = '|';
    //     field[i][m - 1] = '|';
    // }
    // for (int j = 0; j < m; ++j) {
    //     field[0][j] = '-';
    //     field[n - 1][j] = '-';
    // }
    // for (int i = 1; i < n - 1; ++i) {
    //     for (int j = 1; j < m - 1; ++j) {
    //         field[i][j] = ' ';
    //     }
    // }

    // DisplayField(n, m, field);

    initscr();
    cbreak();
    noecho();

    int input;
    
    
    WINDOW* fieldWindow = newwin(n, m, 0, 0);
    wborder(fieldWindow, 0, 0, 0, 0, 0, 0, 0, 0);
    wrefresh(fieldWindow);
    
    while (true) {
        input = wgetch(fieldWindow);
        enum Direction direction = GetDirection(input);
        
        if (direction != INVALID) {
            waddch(fieldWindow, direction);
        }
        
        wrefresh(fieldWindow);
    }

    endwin();
    return 0;
}
