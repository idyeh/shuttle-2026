/* L12-P1: 综合排错诊所 (4 处经典复合 Bug 的修复版) */
#include <stdio.h>

static void analyze_scores(const int scores[], int n) {
    int sum = 0;
    int pass_count = 0;
    int above_avg = 0;
    unsigned flags = 0u;

    for (int i = 0; i < n; ++i) {           /* 修复 1: i < n 避免越界 */
        sum += scores[i];
        if (scores[i] >= 60) ++pass_count;
        if (scores[i] == 100) flags |= 1u;  /* 修复 2 & 3: == 比较，|= 置位 */
        if (scores[i] < 60)   flags |= 2u;  /* 修复 3: |= 置位不覆盖已有标志 */
    }

    int avg = sum / n;
    for (int i = 0; i < n; ++i) {
        if (scores[i] > avg) ++above_avg;
    }

    int pass_pct = pass_count * 100 / n;    /* 修复 4: 先乘 100 再整除 */
    printf("avg=%d above=%d pass_pct=%d%% flags=0x%02X\n",
           avg, above_avg, pass_pct, flags);
}

int main(void) {
    int case1[5] = {100, 80, 70, 50, 50};
    int case2[2] = {100, 55};

    analyze_scores(case1, 5);
    analyze_scores(case2, 2);
    return 0;
}
