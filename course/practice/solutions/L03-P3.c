/* L03-P3: 3 状态自动机判断超长二进制数能否被 3 整除 */
#include <stdio.h>

typedef enum {
    REM0,
    REM1,
    REM2
} RemState;

RemState rem_step(RemState cur, char bit) {
    switch (cur) {
        case REM0: return (bit == '0') ? REM0 : REM1;
        case REM1: return (bit == '0') ? REM2 : REM0;
        case REM2: return (bit == '0') ? REM1 : REM2;
        default:   return REM0;
    }
}

int main(void) {
    RemState state = REM0;
    int ch = 0;
    int seen_bit = 0;

    while ((ch = getchar()) != EOF) {
        if (ch == '0' || ch == '1') {
            state = rem_step(state, (char)ch);
            seen_bit = 1;
        }
    }

    if (!seen_bit) {
        return 1;
    }
    printf("%s\n", (state == REM0) ? "YES" : "NO");
    return 0;
}
