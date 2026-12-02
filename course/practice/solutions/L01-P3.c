/* L01-P3: 纯整数四舍五入百分比 (不使用浮点数或 if) */
#include <stdio.h>

int main(void) {
    int done = 0;
    int total = 1;
    if (scanf("%d %d", &done, &total) != 2) {
        return 1;
    }

    int pct = (done * 100 + total / 2) / total;
    printf("%d%%\n", pct);
    return 0;
}
