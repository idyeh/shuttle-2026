/* L10-P3: 带「时间去抖 (Debounce)」的迟滞告警器 */
#include <stdio.h>

typedef struct {
    int low;
    int high;
    int k;
    int alarm;
    int hi_streak;
    int lo_streak;
} DebouncedAlarm;

void alarm_init(DebouncedAlarm *a, int low, int high, int k) {
    a->low = low;
    a->high = high;
    a->k = k;
    a->alarm = 0;
    a->hi_streak = 0;
    a->lo_streak = 0;
}

int alarm_update(DebouncedAlarm *a, int val) {
    if (!a->alarm) {
        if (val >= a->high) {
            a->hi_streak += 1;
            if (a->hi_streak >= a->k) {
                a->alarm = 1;
                a->hi_streak = 0;
                a->lo_streak = 0;
            }
        } else {
            a->hi_streak = 0;
        }
    } else {
        if (val <= a->low) {
            a->lo_streak += 1;
            if (a->lo_streak >= a->k) {
                a->alarm = 0;
                a->lo_streak = 0;
                a->hi_streak = 0;
            }
        } else {
            a->lo_streak = 0;
        }
    }
    return a->alarm;
}

int main(void) {
    int low = 0, high = 0, k = 1, n = 0;
    if (scanf("%d %d %d %d", &low, &high, &k, &n) != 4 || k < 1 || n < 0) {
        return 1;
    }

    DebouncedAlarm a;
    alarm_init(&a, low, high, k);

    for (int i = 0; i < n; ++i) {
        int val = 0;
        if (scanf("%d", &val) != 1) {
            break;
        }
        int st = alarm_update(&a, val);
        if (i > 0) {
            putchar(' ');
        }
        printf("%d", st);
    }
    putchar('\n');
    return 0;
}
