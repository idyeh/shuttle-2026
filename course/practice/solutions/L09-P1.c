/* L09-P1: 门诊分诊叫号队列 (固定容量 FIFO) */
#include <stdio.h>

#define PQ_CAP 4

typedef struct {
    int id;
    char name[16];
} Patient;

typedef struct {
    Patient items[PQ_CAP];
    int count;
} PatientQueue;

void pq_init(PatientQueue *q) {
    q->count = 0;
}

int pq_enqueue(PatientQueue *q, Patient p) {
    if (q->count >= PQ_CAP) {
        return 0;
    }
    q->items[q->count] = p;
    q->count += 1;
    return 1;
}

int pq_dequeue(PatientQueue *q, Patient *out) {
    if (q->count <= 0) {
        return 0;
    }
    *out = q->items[0];
    for (int i = 1; i < q->count; ++i) {
        q->items[i - 1] = q->items[i];
    }
    q->count -= 1;
    return 1;
}

int main(void) {
    PatientQueue q;
    pq_init(&q);

    int n = 0;
    if (scanf("%d", &n) != 1) {
        return 1;
    }

    for (int i = 0; i < n; ++i) {
        char cmd = '\0';
        if (scanf(" %c", &cmd) != 1) {
            break;
        }
        if (cmd == 'E') {
            Patient p;
            if (scanf("%d %15s", &p.id, p.name) != 2) break;
            printf("%s\n", pq_enqueue(&q, p) ? "OK" : "FULL");
        } else if (cmd == 'D') {
            Patient out;
            if (pq_dequeue(&q, &out)) {
                printf("CALL %d %s\n", out.id, out.name);
            } else {
                printf("EMPTY\n");
            }
        } else if (cmd == 'S') {
            printf("COUNT %d\n", q.count);
        }
    }
    return 0;
}
