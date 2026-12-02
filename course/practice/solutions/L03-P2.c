/* L03-P2: 投币自动售货机状态机 */
#include <stdio.h>

typedef enum {
    M0 = 0,
    M1 = 1,
    M2 = 2
} BalanceState;

BalanceState vending_step(BalanceState cur, int ev) {
    if (ev == 0) {
        printf("REFUND %d\n", (int)cur);
        return M0;
    }

    switch (cur) {
        case M0:
            if (ev == 1) {
                printf("WAIT 1\n");
                return M1;
            }
            if (ev == 2) {
                printf("WAIT 2\n");
                return M2;
            }
            return M0;
        case M1:
            if (ev == 1) {
                printf("WAIT 2\n");
                return M2;
            }
            if (ev == 2) {
                printf("DISPENSE 0\n");
                return M0;
            }
            return M1;
        case M2:
            if (ev == 1) {
                printf("DISPENSE 0\n");
                return M0;
            }
            if (ev == 2) {
                printf("DISPENSE 1\n");
                return M0;
            }
            return M2;
        default:
            return M0;
    }
}

int main(void) {
    int n = 0;
    if (scanf("%d", &n) != 1) {
        return 1;
    }

    BalanceState state = M0;
    for (int i = 0; i < n; ++i) {
        int ev = 0;
        if (scanf("%d", &ev) != 1) {
            break;
        }
        state = vending_step(state, ev);
    }
    return 0;
}
