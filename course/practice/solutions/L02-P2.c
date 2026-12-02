/* L02-P2: 三角形合法性与分类 */
#include <stdio.h>

int triangle_type(int a, int b, int c) {
    if (a <= 0 || b <= 0 || c <= 0) {
        return 0;
    }
    if (a + b <= c || a + c <= b || b + c <= a) {
        return 0;
    }
    if (a == b && b == c) {
        return 1;
    }
    if (a == b || a == c || b == c) {
        return 2;
    }
    return 3;
}

int main(void) {
    int a = 0, b = 0, c = 0;
    if (scanf("%d %d %d", &a, &b, &c) != 3) {
        return 1;
    }
    printf("%d\n", triangle_type(a, b, c));
    return 0;
}
