/* L02-P3: 会议室区间重叠时长 (用 max/min 消除分支爆炸) */
#include <stdio.h>

static int max2(int a, int b) {
    return (a > b) ? a : b;
}

static int min2(int a, int b) {
    return (a < b) ? a : b;
}

int overlap_minutes(int s1, int e1, int s2, int e2) {
    int start = max2(s1, s2);
    int end = min2(e1, e2);
    if (end > start) {
        return end - start;
    }
    return 0;
}

int main(void) {
    int s1 = 0, e1 = 0, s2 = 0, e2 = 0;
    if (scanf("%d %d %d %d", &s1, &e1, &s2, &e2) != 4) {
        return 1;
    }
    printf("%d\n", overlap_minutes(s1, e1, s2, e2));
    return 0;
}
