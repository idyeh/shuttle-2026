/* L01-P2: 货箱向上取整装箱 (不用 if 处理整除边界) */
#include <stdio.h>

int main(void) {
    int n = 0;
    int cap = 1;
    if (scanf("%d %d", &n, &cap) != 2) {
        return 1;
    }

    int boxes = (n + cap - 1) / cap;
    int last = (n - 1) % cap + 1;

    printf("boxes=%d last=%d\n", boxes, last);
    return 0;
}
