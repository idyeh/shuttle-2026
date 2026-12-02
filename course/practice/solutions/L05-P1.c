/* L05-P1: 影院选座：统计存在至少 k 个连续空座的排数 */
#include <stdio.h>

int main(void) {
    int R = 0, C = 0, k = 0;
    char seats[20][24];

    if (scanf("%d %d %d", &R, &C, &k) != 3) {
        return 1;
    }
    if (R < 1 || R > 20 || C < 1 || C > 20 || k < 1 || k > C) {
        return 1;
    }

    for (int r = 0; r < R; ++r) {
        if (scanf("%23s", seats[r]) != 1) {
            return 1;
        }
    }

    int good_rows = 0;
    for (int r = 0; r < R; ++r) {
        int streak = 0;
        int ok = 0;
        for (int c = 0; c < C; ++c) {
            if (seats[r][c] == '.') {
                ++streak;
                if (streak >= k) {
                    ok = 1;
                }
            } else {
                streak = 0;
            }
        }
        if (ok) {
            ++good_rows;
        }
    }

    printf("%d\n", good_rows);
    return 0;
}
