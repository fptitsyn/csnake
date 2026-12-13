#include <stdint.h>
#include <ncurses.h>
#include <time.h>

const int64_t NANOSECS_IN_SECS = 1000000000;
float speedMultiplier = 1;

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
    
    enum Direction direction = RIGHT;
    
    struct timespec prevTs;
    timespec_get(&prevTs, TIME_UTC);

    WINDOW* fieldWindow = newwin(n, m, 0, 0);
    wborder(fieldWindow, 0, 0, 0, 0, 0, 0, 0, 0);
    wmove(fieldWindow, 1, 1);
    wrefresh(fieldWindow);
    
    nodelay(fieldWindow, 1);
    
    while (true) {
        struct timespec ts;
        timespec_get(&ts, TIME_UTC);

        if (GetTimespecDiscrepancy(ts, prevTs) > NANOSECS_IN_SECS * speedMultiplier) {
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
            
            mvwaddch(fieldWindow, y + offsetY, x + offsetX, snake[0]);
            
            int newY, newX;
            getyx(fieldWindow, newY, newX);
            if (newX == m || newX == 0 || newY == n - 1 || newY == 0) {
                break;
            }
            
            wmove(fieldWindow, y + offsetY, x + offsetX);
            wrefresh(fieldWindow);
        }

        if ((input = wgetch(fieldWindow)) != ERR) {
            direction = GetDirection(input);
        }   
    }

    endwin();
    return 0;
}
