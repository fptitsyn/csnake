#include <stddef.h>
#include <stdint.h>
#include <ncurses.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>

const int64_t NANOSECS_IN_SECS = 1000000000;
const double BASE = 0.5;
double speedMultiplier = 1;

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

bool IsPointInArr(int x, int y, Point arr[], size_t arrSize) {
    for (int i = 0; i < arrSize; ++i) {
        if (arr[i].x == x && arr[i].y == y) {
            return true;
        }
    }

    return false;
}

void SpawnApple(WINDOW* window, int rows, int cols, Point snake[], size_t snakeSize) {
    bool isInArr;
    char currChar;
    do {
        int randX = 1 + rand() % (cols - 1);
        int randY = 1 + rand() % (rows - 1);
        isInArr = IsPointInArr(randX, randY, snake, snakeSize);
        wmove(window, randY, randX);
        currChar = winch(window);
    } while (isInArr || currChar != ' ');

    waddch(window, '@');
}

int main() {
    srand(time(NULL));

    int rows = 8;
    int cols = 16;

    initscr();
    cbreak();
    noecho();

    Point snake[(rows - 1) * (cols - 1)];
    size_t snakeSize = 0;
    Point head = {
        .c = '0',
        .x = cols / 2,
        .y = rows / 2
    };
    snake[snakeSize] = head;
    snakeSize++;

    snakeSize = AppendSnakeTail(snake, snakeSize);

    enum Direction direction = RIGHT;

    struct timespec prevTs;
    timespec_get(&prevTs, TIME_UTC);

    WINDOW* fieldWindow = newwin(rows, cols, 0, 0);
    wborder(fieldWindow, 0, 0, 0, 0, 0, 0, 0, 0);

    wmove(fieldWindow, snake[0].y, snake[1].x);
    wrefresh(fieldWindow);

    nodelay(fieldWindow, 1);

    int input;

    SpawnApple(fieldWindow, rows, cols, snake, snakeSize);
    while (true) {
        struct timespec ts;
        timespec_get(&ts, TIME_UTC);

        speedMultiplier = 1 / sqrt((double)snakeSize);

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

            bool hitItself = 0;
            int prevX = 0, prevY = 0;

            for (int i = 0; i < snakeSize; ++i) {
                mvwaddch(fieldWindow, snake[i].y, snake[i].x, ' ');
                wrefresh(fieldWindow);
                int newY, newX;
                if (i == 0) {
                    newY = snake[i].y + offsetY;
                    newX = snake[i].x + offsetX;
                    
                    if (IsPointInArr(newX, newY, snake, snakeSize)) {
                        hitItself = 1;
                        break;
                    }
                }
                else {
                    newY = prevY;
                    newX = prevX;
                }
                
                wmove(fieldWindow, newY, newX);
                if (i == 0) {
                    int currChar = winch(fieldWindow);
                    if (currChar == '@') {
                        snakeSize = AppendSnakeTail(snake, snakeSize);
                        SpawnApple(fieldWindow, rows, cols, snake, snakeSize);
                        wmove(fieldWindow, newY, newX);
                        wrefresh(fieldWindow);
                    }
                }
                waddch(fieldWindow, snake[i].c);
                prevX = snake[i].x;
                prevY = snake[i].y;
                snake[i].x = newX;
                snake[i].y = newY;

                wmove(fieldWindow, snake[0].y, snake[0].x);
                wrefresh(fieldWindow);
            }

            // for (int i = 1; i < snakeSize; ++i) {
            //     if (snake[0].x == snake[i].x && snake[0].y == snake[i].y) {
            //         hitItself = 1;
            //         break;
            //     }
            // }

            if (hitItself == 1) {
                break;
            }

            if (snake[0].x == cols - 1 || snake[0].x == 0 || snake[0].y == rows - 1 || snake[0].y == 0) {  // out of bounds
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
