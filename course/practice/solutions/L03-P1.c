/* L03-P1: 智能台灯三档循环开关 (enum + switch) */
#include <stdio.h>

typedef enum {
    LAMP_OFF,
    LAMP_LOW,
    LAMP_HIGH
} LampState;

LampState lamp_step(LampState cur, char event) {
    if (event == 'L') {
        return LAMP_OFF;
    }
    if (event != 'P') {
        return cur;
    }
    switch (cur) {
        case LAMP_OFF:  return LAMP_LOW;
        case LAMP_LOW:  return LAMP_HIGH;
        case LAMP_HIGH: return LAMP_OFF;
        default:        return LAMP_OFF;
    }
}

void print_state(LampState s) {
    switch (s) {
        case LAMP_OFF:  printf("OFF\n");  break;
        case LAMP_LOW:  printf("LOW\n");  break;
        case LAMP_HIGH: printf("HIGH\n"); break;
        default:        printf("OFF\n");  break;
    }
}

int main(void) {
    int n = 0;
    if (scanf("%d", &n) != 1) {
        return 1;
    }

    LampState state = LAMP_OFF;
    for (int i = 0; i < n; ++i) {
        char ev = '\0';
        if (scanf(" %c", &ev) != 1) {
            break;
        }
        state = lamp_step(state, ev);
        print_state(state);
    }
    return 0;
}
