/* L04-P2: 3 点滑动中值滤波 */
#include <stdio.h>

int median3(int x, int y, int z) {
    int min_v = x;
    int max_v = x;
    if (y < min_v) min_v = y;
    if (z < min_v) min_v = z;
    if (y > max_v) max_v = y;
    if (z > max_v) max_v = z;
    return x + y + z - min_v - max_v;
}

int main(void) {
    int n = 0;
    int a[100];
    if (scanf("%d", &n) != 1 || n < 3 || n > 100) {
        return 1;
    }
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &a[i]) != 1) {
            return 1;
        }
    }

    for (int i = 1; i <= n - 2; ++i) {
        if (i > 1) {
            printf(" ");
        }
        printf("%d", median3(a[i - 1], a[i], a[i + 1]));
    }
    printf("\n");
    return 0;
}
