/* L09-P3: 防饥饿的双队列急诊调度器 */
#include <stdio.h>

#define Q_CAP 8

typedef struct {
    int ids[Q_CAP];
    int head;
    int count;
} IntQueue;

static void iq_init(IntQueue *q) {
    q->head = 0;
    q->count = 0;
}

static int iq_push(IntQueue *q, int id) {
    if (q->count >= Q_CAP) {
        return 0;
    }
    q->ids[(q->head + q->count) % Q_CAP] = id;
    q->count += 1;
    return 1;
}

static int iq_pop(IntQueue *q, int *out) {
    if (q->count <= 0) {
        return 0;
    }
    *out = q->ids[q->head];
    q->head = (q->head + 1) % Q_CAP;
    q->count -= 1;
    return 1;
}

int main(void) {
    IntQueue urgent, normal;
    iq_init(&urgent);
    iq_init(&normal);
    int urgent_streak = 0;

    int n = 0;
    if (scanf("%d", &n) != 1) {
        return 1;
    }

    for (int i = 0; i < n; ++i) {
        char cmd = '\0';
        if (scanf(" %c", &cmd) != 1) {
            break;
        }
        if (cmd == 'U') {
            int id = 0;
            if (scanf("%d", &id) != 1) break;
            if (!iq_push(&urgent, id)) {
                printf("FULL\n");
            }
        } else if (cmd == 'N') {
            int id = 0;
            if (scanf("%d", &id) != 1) break;
            if (!iq_push(&normal, id)) {
                printf("FULL\n");
            }
        } else if (cmd == 'C') {
            int id = 0;
            if (urgent.count == 0 && normal.count == 0) {
                printf("EMPTY\n");
            } else if (urgent.count > 0 && normal.count == 0) {
                iq_pop(&urgent, &id);
                urgent_streak += 1;
                printf("CALL %d\n", id);
            } else if (urgent.count == 0 && normal.count > 0) {
                iq_pop(&normal, &id);
                urgent_streak = 0;
                printf("CALL %d\n", id);
            } else {
                if (urgent_streak < 2) {
                    iq_pop(&urgent, &id);
                    urgent_streak += 1;
                } else {
                    iq_pop(&normal, &id);
                    urgent_streak = 0;
                }
                printf("CALL %d\n", id);
            }
        }
    }
    return 0;
}
