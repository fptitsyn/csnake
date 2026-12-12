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

int main() {
    int n = 8;
    int m = 16;
    char field[n][m];
    
    for (int i = 0; i < n; ++i) {
        field[i][0] = '|';
        field[i][m - 1] = '|';
    }
    for (int j = 0; j < m; ++j) {
        field[0][j] = '-';
        field[n - 1][j] = '-';
    }
    for (int i = 1; i < n - 1; ++i) {
        for (int j = 1; j < m - 1; ++j) {
            field[i][j] = ' ';
        }
    }
    
    DisplayField(n, m, field);
    
    cbreak();
    echo();
    initscr();
    
    // char input = '!';
    // while (input != ' ') {
        // scanf("%c", &input);
        // switch (input) {
        //     case 'w':
                
        // }
        // field[n / 2][m / 2] = input;
        DisplayField(n, m, field);
        refresh();
    // }
    
    endwin();
    return 0;
}