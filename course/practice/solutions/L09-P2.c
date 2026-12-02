/* L09-P2: O(1) 循环队列 (Ring Buffer) 与不变量自检 */
#include <stdio.h>

#define RB_CAP 5

typedef struct {
    int data[RB_CAP];
    int head;
    int count;
} RingQueue;

void rb_init(RingQueue *q) {
    q->head = 0;
    q->count = 0;
}

int rb_valid(const RingQueue *q) {
    return (q->head >= 0 && q->head < RB_CAP &&
            q->count >= 0 && q->count <= RB_CAP);
}

int rb_push(RingQueue *q, int val) {
    if (q->count >= RB_CAP) {
        return 0;
    }
    int tail = (q->head + q->count) % RB_CAP;
    q->data[tail] = val;
    q->count += 1;
    return 1;
}

int rb_pop(RingQueue *q, int *out) {
    if (q->count <= 0) {
        return 0;
    }
    *out = q->data[q->head];
    q->head = (q->head + 1) % RB_CAP;
    q->count -= 1;
    return 1;
}

int main(void) {
    RingQueue q;
    rb_init(&q);

    int n = 0;
    if (scanf("%d", &n) != 1) {
        return 1;
    }

    for (int i = 0; i < n; ++i) {
        char cmd = '\0';
        if (scanf(" %c", &cmd) != 1) {
            break;
        }
        if (cmd == 'P') {
            int val = 0;
            if (scanf("%d", &val) != 1) break;
            if (rb_push(&q, val)) {
                printf("PUSH OK (head=%d count=%d)\n", q.head, q.count);
            } else {
                printf("PUSH FULL (head=%d count=%d)\n", q.head, q.count);
            }
        } else if (cmd == 'G') {
            int val = 0;
            if (rb_pop(&q, &val)) {
                printf("POP %d (head=%d count=%d)\n", val, q.head, q.count);
            } else {
                printf("POP EMPTY (head=%d count=%d)\n", q.head, q.count);
            }
        }
        if (!rb_valid(&q)) {
            fprintf(stderr, "INVARIANT VIOLATED\n");
            return 2;
        }
    }
    return 0;
}
