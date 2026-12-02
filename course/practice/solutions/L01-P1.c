/* L01-P1: 秒数拆分为「时:分:秒」 (不使用 if 或循环) */
#include <stdio.h>

int main(void) {
    int total_sec = 0;
    if (scanf("%d", &total_sec) != 1) {
        return 1;
    }

    int hours = total_sec / 3600;
    int rem = total_sec % 3600;
    int minutes = rem / 60;
    int seconds = rem % 60;

    printf("%d:%d:%d\n", hours, minutes, seconds);
    return 0;
}
