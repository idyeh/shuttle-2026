/* L02-P1: 阶梯电价计费函数 (单位：角) */
#include <stdio.h>

int calc_bill(int kwh) {
    if (kwh < 0) {
        return -1;
    }
    if (kwh <= 100) {
        return kwh * 5;
    }
    if (kwh <= 200) {
        return 100 * 5 + (kwh - 100) * 6;
    }
    return 100 * 5 + 100 * 6 + (kwh - 200) * 8;
}

int main(void) {
    int kwh = 0;
    if (scanf("%d", &kwh) != 1) {
        return 1;
    }
    printf("%d\n", calc_bill(kwh));
    return 0;
}
