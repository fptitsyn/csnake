#include <stdint.h>
#include <ncurses.h>
#include <time.h>

int64_t nanosecsInSec = 1000000000;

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

int64_t GetTimespecDiscrepancy(struct timespec ts1, struct timespec ts2) {
    int64_t secsInNano = (ts1.tv_sec - ts2.tv_sec) * nanosecsInSec;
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

    while (true) {
        struct timespec ts;
        timespec_get(&ts, TIME_UTC);

        if (GetTimespecDiscrepancy(ts, prevTs) > nanosecsInSec) {
            // move snake
        }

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
