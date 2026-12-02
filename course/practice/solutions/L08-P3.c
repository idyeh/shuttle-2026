/* L08-P3: 位运算代数技巧：寻落单编号 (XOR) & 判 2 的幂 */
#include <stdio.h>

int find_single(const int ids[], int n) {
    int acc = 0;
    for (int i = 0; i < n; ++i) {
        acc ^= ids[i];
    }
    return acc;
}

int is_power_of_two(unsigned x) {
    return (x != 0u) && ((x & (x - 1u)) == 0u);
}

int main(void) {
    int n = 0;
    int ids[100];
    unsigned x = 0u;

    if (scanf("%d", &n) != 1 || n < 1 || n > 100) {
        return 1;
    }
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &ids[i]) != 1) {
            return 1;
        }
    }
    if (scanf("%u", &x) != 1) {
        return 1;
    }

    printf("single=%d pow2=%d\n", find_single(ids, n), is_power_of_two(x));
    return 0;
}
