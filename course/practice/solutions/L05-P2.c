/* L05-P2: 扫雷数字棋盘生成器 (8 方向偏移数组 + 索引前边界检查) */
#include <stdio.h>

int main(void) {
    int R = 0, C = 0;
    char grid[20][24];
    const int dr[8] = {-1, -1, -1,  0, 0,  1, 1, 1};
    const int dc[8] = {-1,  0,  1, -1, 1, -1, 0, 1};

    if (scanf("%d %d", &R, &C) != 2 || R < 1 || R > 20 || C < 1 || C > 20) {
        return 1;
    }
    for (int r = 0; r < R; ++r) {
        if (scanf("%23s", grid[r]) != 1) {
            return 1;
        }
    }

    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            if (grid[r][c] == '*') {
                putchar('*');
            } else {
                int mines = 0;
                for (int d = 0; d < 8; ++d) {
                    int nr = r + dr[d];
                    int nc = c + dc[d];
                    if (nr >= 0 && nr < R && nc >= 0 && nc < C) {
                        if (grid[nr][nc] == '*') {
                            ++mines;
                        }
                    }
                }
                putchar('0' + mines);
            }
        }
        putchar('\n');
    }
    return 0;
}
