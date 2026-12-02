/* L11-P2: 会议室预订冲突全面排查 */
#include <stdio.h>

typedef struct {
    int id;
    int start;
    int end;
} Booking;

typedef struct {
    int a;
    int b;
} Pair;

static int conflicts(const Booking *x, const Booking *y) {
    return (x->start < y->end) && (y->start < x->end);
}

int main(void) {
    int n = 0;
    Booking list[20];
    if (scanf("%d", &n) != 1 || n < 1 || n > 20) {
        return 1;
    }
    for (int i = 0; i < n; ++i) {
        if (scanf("%d %d %d", &list[i].id, &list[i].start, &list[i].end) != 3) {
            return 1;
        }
    }

    Pair pairs[200];
    int pcount = 0;

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (conflicts(&list[i], &list[j])) {
                int lo = (list[i].id < list[j].id) ? list[i].id : list[j].id;
                int hi = (list[i].id < list[j].id) ? list[j].id : list[i].id;
                pairs[pcount].a = lo;
                pairs[pcount].b = hi;
                ++pcount;
            }
        }
    }

    if (pcount == 0) {
        printf("NO CONFLICT\n");
        return 0;
    }

    /* 简单选择排序：按 (a, b) 字典序升序排列 */
    for (int i = 0; i < pcount; ++i) {
        int best = i;
        for (int j = i + 1; j < pcount; ++j) {
            if (pairs[j].a < pairs[best].a ||
                (pairs[j].a == pairs[best].a && pairs[j].b < pairs[best].b)) {
                best = j;
            }
        }
        if (best != i) {
            Pair tmp = pairs[i];
            pairs[i] = pairs[best];
            pairs[best] = tmp;
        }
    }

    for (int i = 0; i < pcount; ++i) {
        printf("%d %d\n", pairs[i].a, pairs[i].b);
    }
    return 0;
}
