#include <stddef.h>
#include <stdint.h>
#include <ncurses.h>
#include <time.h>

const int64_t NANOSECS_IN_SECS = 1000000000;
float speedMultiplier = 0.5;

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

typedef struct {
    int x;
    int y;
    char c;
} Point;

size_t AppendSnakeTail(Point snake[], size_t snakeSize) {
    Point newPoint = {
        .x = 1,
        .y = 1,
        .c = '#'
    };
    snake[snakeSize] = newPoint;
    snakeSize++;
    
    return snakeSize;
}

void WClearPoint(WINDOW* window, Point* point) {
    mvwaddch(window, point->y, point->x, ' ');
    wrefresh(window);
}

int main() {
    int n = 8;
    int m = 16;

    initscr();
    cbreak();
    noecho();

    Point snake[n * m];
    size_t snakeSize = 0;
    Point head = {
        .c = '0',
        .x = 4,
        .y = 2
    };
    snake[snakeSize] = head;
    snakeSize++;
   
    snakeSize = AppendSnakeTail(snake, snakeSize);
    
    Point apples[n * m];
    size_t appleCount = 0;

    enum Direction direction = RIGHT;

    struct timespec prevTs;
    timespec_get(&prevTs, TIME_UTC);

    WINDOW* fieldWindow = newwin(n, m, 0, 0);
    wborder(fieldWindow, 0, 0, 0, 0, 0, 0, 0, 0);
    
    mvwaddch(fieldWindow, 5, 5, '@');
    Point apple = {
        .x = 5,
        .y = 5,
        .c = '@'
    };
    apples[appleCount] = apple;
    wrefresh(fieldWindow);

    nodelay(fieldWindow, 1);

    int input;
    
    while (true) {
        struct timespec ts;
        timespec_get(&ts, TIME_UTC);

        if (GetTimespecDiscrepancy(ts, prevTs) > NANOSECS_IN_SECS * speedMultiplier) {
            prevTs = ts;
            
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
            
            int prevX = 0, prevY = 0;
            for (int i = 0; i < snakeSize; ++i) {
                WClearPoint(fieldWindow, &snake[i]);
                int newY, newX;
                if (i == 0) {
                    newY = snake[i].y + offsetY;
                    newX = snake[i].x + offsetX;
                }
                else {
                    newY = prevY;
                    newX = prevX;
                }

                wmove(fieldWindow, newY, newX);
                if (i == 0 && winch(fieldWindow) == '@') {        
                   snakeSize = AppendSnakeTail(snake, snakeSize);
                }
                waddch(fieldWindow, snake[i].c);
                prevX = snake[i].x;
                prevY = snake[i].y;
                snake[i].x = newX;
                snake[i].y = newY;

                wmove(fieldWindow, snake[0].y, snake[0].x);
                wrefresh(fieldWindow);
            }

            if (snake[0].x == m - 1 || snake[0].x == 0 || snake[0].y == n - 1 || snake[0].y == 0) {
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
