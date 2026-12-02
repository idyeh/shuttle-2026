/* L11-P3: 一维元胞自动机 (同步演化 + 双缓冲) */
#include <stdio.h>

int main(void) {
    int n = 0, T = 0;
    char init_str[64];
    int cur[40];
    int next[40];

    if (scanf("%d %d", &n, &T) != 2 || n < 3 || n > 40 || T < 1 || T > 20) {
        return 1;
    }
    if (scanf("%63s", init_str) != 1) {
        return 1;
    }

    for (int i = 0; i < n; ++i) {
        cur[i] = (init_str[i] == '1') ? 1 : 0;
    }

    for (int step = 0; step < T; ++step) {
        for (int i = 0; i < n; ++i) {
            int left = (i > 0) ? cur[i - 1] : 0;
            int right = (i + 1 < n) ? cur[i + 1] : 0;
            next[i] = left ^ right;
        }
        for (int i = 0; i < n; ++i) {
            cur[i] = next[i];
            putchar(cur[i] ? '#' : '.');
        }
        putchar('\n');
    }
    return 0;
}
