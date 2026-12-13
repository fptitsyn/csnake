#include <stdint.h>
#include <ncurses.h>
#include <time.h>

const int64_t NANOSECS_IN_SECS = 1000000000;

enum Direction {
    UP, RIGHT, DOWN, LEFT , INVALID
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

int64_t GetTimespecDiscrepancy(struct timespec ts1, struct timespec ts2) {
    int64_t secsInNano = (ts1.tv_sec - ts2.tv_sec) * NANOSECS_IN_SECS;
    return secsInNano + ts1.tv_nsec - ts2.tv_nsec;
}

int main() {
    int n = 8;
    int m = 16;

    initscr();
    cbreak();
    noecho();

    int input;
    char snake[n * m];
    snake[0] = '#';

    WINDOW* fieldWindow = newwin(n, m, 0, 0);
    wborder(fieldWindow, 0, 0, 0, 0, 0, 0, 0, 0);
    wrefresh(fieldWindow);

    struct timespec prevTs;
    timespec_get(&prevTs, TIME_UTC);
    // mvwaddch(fieldWindow, n / 2, m / 2, snake[0]);
    
    enum Direction direction = RIGHT;
    wmove(fieldWindow, 1, 1);
    wrefresh(fieldWindow);
    
    while (true) {
        struct timespec ts;
        timespec_get(&ts, TIME_UTC);

        if (GetTimespecDiscrepancy(ts, prevTs) > NANOSECS_IN_SECS) {
            prevTs = ts;
            
            int y, x;
            getyx(fieldWindow, y, x);
            if (x == m - 1) {
                if (y == n - 1) {
                    break;
                }
                
                wmove(fieldWindow, y + 1, 1);
                wrefresh(fieldWindow);
                continue;
            }
            
            mvwaddch(fieldWindow, y, x, snake[0]);
            wrefresh(fieldWindow);
        }

        // input = wgetch(fieldWindow);
        // direction = GetDirection(input);

        // if (direction != INVALID) {
        //     // waddch(fieldWindow, direction);
        // }

        // wrefresh(fieldWindow);
    }

    endwin();
    return 0;
}
