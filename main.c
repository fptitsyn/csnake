#include <stddef.h>
#include <stdint.h>
#include <ncurses.h>
#include <time.h>

const int64_t NANOSECS_IN_SECS = 1000000000;
float speedMultiplier = 1;

enum Direction {
    UP, RIGHT, DOWN, LEFT, INVALID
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

struct Point {
    int x;
    int y;
    char c;
};

void WClearPoint(WINDOW* window, struct Point* point) {
    // mvwdelch(window, point->y, point->x);
    mvwaddch(window, point->y, point->x, ' ');
    wrefresh(window);
}

int main() {
    int n = 8;
    int m = 16;

    initscr();
    cbreak();
    noecho();

    int input;

    struct Point snake[n * m];
    size_t snakeSize = 0;
    struct Point head = {
        .c = '0',
        .x = 2,
        .y = 1
    };
    snake[0] = head;
    snakeSize++;
    struct Point second = {
        .c = '#',
        .x = 1,
        .y = 1
    };
    snake[1] = second;
    snakeSize++;

    enum Direction direction = RIGHT;

    struct timespec prevTs;
    timespec_get(&prevTs, TIME_UTC);

    WINDOW* fieldWindow = newwin(n, m, 0, 0);
    wborder(fieldWindow, 0, 0, 0, 0, 0, 0, 0, 0);
    wmove(fieldWindow, 1, 2);
    wrefresh(fieldWindow);

    nodelay(fieldWindow, 1);

    while (true) {
        struct timespec ts;
        timespec_get(&ts, TIME_UTC);

        if (GetTimespecDiscrepancy(ts, prevTs) > NANOSECS_IN_SECS * speedMultiplier) {
            prevTs = ts;

            int y, x;
            getyx(fieldWindow, y, x);

            int offsetY = 0, offsetX = 0;
            if (direction != INVALID) {
                switch (direction) {
                    case UP:
                        offsetY = -1;
                        break;
                    case RIGHT:
                        offsetX = 1;
                        break;
                    case DOWN:
                        offsetY = 1;
                        break;
                    case LEFT:
                        offsetX = -1;
                        break;
                    default:
                        offsetX = 1;
                        offsetY = 0;
                }
            }

            for (int i = 0; i < snakeSize; ++i) {
                WClearPoint(fieldWindow, &snake[i]);
                int newY, newX;
                if (i == 0) {
                    newY = snake[i].y + offsetY;
                    newX = snake[i].x + offsetX;
                }
                else {
                    newY = snake[i-1].y;
                    newX = snake[i-1].x;
                }

                mvwaddch(fieldWindow, newY, newX, snake[i].c);
                snake[i].x = newX;
                snake[i].y = newY;

                wmove(fieldWindow, newY, newX);
                wrefresh(fieldWindow);
            }

            if (snake[0].x == m || snake[0].x == 0 || snake[0].y == n - 1 || snake[0].y == 0) {
                break;
            }
            
            wrefresh(fieldWindow);
        }

        if ((input = wgetch(fieldWindow)) != ERR) {
            direction = GetDirection(input);
        }
    }

    endwin();
    return 0;
}
