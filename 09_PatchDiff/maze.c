#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 6
#define SIDE (2 * SIZE + 1)

static char maze[SIDE][SIDE];

static void dig(int row, int col)
{
    const int dr[] = {-2, 2, 0, 0};
    const int dc[] = {0, 0, -2, 2};
    int directions[] = {0, 1, 2, 3};

    maze[row][col] = '.';

    for (int i = 3; i > 0; --i) {
        int j = rand() % (i + 1);
        int tmp = directions[i];
        directions[i] = directions[j];
        directions[j] = tmp;
    }

    for (int i = 0; i < 4; ++i) {
        int d = directions[i];
        int next_row = row + dr[d];
        int next_col = col + dc[d];

        if (next_row > 0 && next_row < SIDE - 1 &&
            next_col > 0 && next_col < SIDE - 1 &&
            maze[next_row][next_col] == '#') {
            maze[row + dr[d] / 2][col + dc[d] / 2] = '.';
            dig(next_row, next_col);
        }
    }
}

int main(void)
{
    srand((unsigned)time(NULL));
    memset(maze, '#', sizeof maze);
    dig(1, 1);

    for (int row = 0; row < SIDE; ++row) {
        for (int col = 0; col < SIDE; ++col)
            putchar(maze[row][col]);
        putchar('\n');
    }

    return 0;
}
