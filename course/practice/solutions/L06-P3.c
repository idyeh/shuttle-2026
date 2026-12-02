/* L06-P3: 带「待确认回执」的闭环门禁发卡器 */
#include <stdio.h>

typedef struct {
    int next_id;
    int issued_count;
    int pending;
    int pending_id;
} Dispenser;

void dispenser_step(Dispenser *d, char ev) {
    if (ev == 'R') {
        if (!d->pending) {
            d->pending = 1;
            d->pending_id = d->next_id;
            printf("SEND %d\n", d->pending_id);
        } else {
            printf("BUSY\n");
        }
    } else if (ev == 'K') {
        if (d->pending) {
            d->issued_count += 1;
            d->next_id += 1;
            d->pending = 0;
            printf("CONFIRMED %d\n", d->pending_id);
        } else {
            printf("IGNORE\n");
        }
    } else if (ev == 'J') {
        if (d->pending) {
            d->pending = 0;
            printf("RETRY %d\n", d->pending_id);
        } else {
            printf("IGNORE\n");
        }
    }
}

int main(void) {
    int start_id = 0, n = 0;
    if (scanf("%d %d", &start_id, &n) != 2) {
        return 1;
    }

    Dispenser d = {start_id, 0, 0, 0};
    for (int i = 0; i < n; ++i) {
        char ev = '\0';
        if (scanf(" %c", &ev) != 1) {
            break;
        }
        dispenser_step(&d, ev);
    }
    printf("TOTAL %d\n", d.issued_count);
    return 0;
}
