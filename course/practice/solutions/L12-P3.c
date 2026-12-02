/* L12-P3: 带不变量自检的单部电梯模拟器 */
#include <stdio.h>

#define EL_MIN_FLOOR 1
#define EL_MAX_FLOOR 10
#define EL_Q_CAP 10

typedef enum {
    EL_IDLE,
    EL_UP,
    EL_DOWN
} ElevatorState;

typedef struct {
    int floor;
    int target;
    int has_target;
    ElevatorState state;
    char last_action;
} Elevator;

typedef struct {
    int floors[EL_Q_CAP];
    int head;
    int count;
} FloorQueue;

static void fq_init(FloorQueue *q) {
    q->head = 0;
    q->count = 0;
}

static int fq_push(FloorQueue *q, int f) {
    if (q->count >= EL_Q_CAP || f < EL_MIN_FLOOR || f > EL_MAX_FLOOR) {
        return 0;
    }
    q->floors[(q->head + q->count) % EL_Q_CAP] = f;
    q->count += 1;
    return 1;
}

static int fq_pop(FloorQueue *q, int *out) {
    if (q->count <= 0) {
        return 0;
    }
    *out = q->floors[q->head];
    q->head = (q->head + 1) % EL_Q_CAP;
    q->count -= 1;
    return 1;
}

static int check_invariants(const Elevator *el) {
    if (el->floor < EL_MIN_FLOOR || el->floor > EL_MAX_FLOOR) {
        fprintf(stderr, "INVARIANT ERROR: floor=%d out of range\n", el->floor);
        return 0;
    }
    if (el->last_action == 'O' && el->floor != el->target) {
        fprintf(stderr, "INVARIANT ERROR: opened at %d != target %d\n",
                el->floor, el->target);
        return 0;
    }
    return 1;
}

int main(void) {
    int k = 0;
    if (scanf("%d", &k) != 1 || k < 1 || k > EL_Q_CAP) {
        return 1;
    }

    FloorQueue q;
    fq_init(&q);
    for (int i = 0; i < k; ++i) {
        int f = 0;
        if (scanf("%d", &f) != 1 || !fq_push(&q, f)) {
            fprintf(stderr, "INVALID REQUEST\n");
            return 1;
        }
    }

    Elevator el = {1, 1, 0, EL_IDLE, 'I'};
    printf("tick,floor,target,action\n");

    int tick = 0;
    while (1) {
        if (!el.has_target) {
            if (!fq_pop(&q, &el.target)) {
                el.state = EL_IDLE;
                break;
            }
            el.has_target = 1;
        }

        if (el.floor < el.target) {
            el.state = EL_UP;
            el.last_action = 'U';
            printf("%d,%d,%d,%c\n", tick, el.floor, el.target, el.last_action);
            el.floor += 1;
        } else if (el.floor > el.target) {
            el.state = EL_DOWN;
            el.last_action = 'D';
            printf("%d,%d,%d,%c\n", tick, el.floor, el.target, el.last_action);
            el.floor -= 1;
        } else {
            el.state = EL_IDLE;
            el.last_action = 'O';
            printf("%d,%d,%d,%c\n", tick, el.floor, el.target, el.last_action);
            el.has_target = 0;
        }

        if (!check_invariants(&el)) {
            return 2;
        }
        ++tick;
    }
    return 0;
}
