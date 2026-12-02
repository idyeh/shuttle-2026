/* L10-P1: 双阈值智能恒温器 (纯决策函数 + 迟滞控制) */
#include <stdio.h>

int thermostat_step(int is_cooling, int temp, int low_th, int high_th) {
    if (low_th >= high_th) {
        return -1;
    }
    if (!is_cooling) {
        return (temp >= high_th) ? 1 : 0;
    }
    return (temp <= low_th) ? 0 : 1;
}

int main(void) {
    int low_th = 0, high_th = 0, state = 0, n = 0;
    if (scanf("%d %d %d %d", &low_th, &high_th, &state, &n) != 4) {
        return 1;
    }
    if (low_th >= high_th || n < 0) {
        printf("INVALID\n");
        return 0;
    }

    int switches = 0;
    for (int i = 0; i < n; ++i) {
        int temp = 0;
        if (scanf("%d", &temp) != 1) {
            break;
        }
        int next = thermostat_step(state, temp, low_th, high_th);
        if (next != state) {
            ++switches;
            state = next;
        }
        if (i > 0) {
            putchar(' ');
        }
        printf("%d", state);
    }
    printf("\nswitches=%d\n", switches);
    return 0;
}
